# Flash-Sale Queue Sharding

A conceptual system-design case study for processing a sudden burst of purchase requests without overselling limited inventory. It connects queue data structures with practical concerns such as partitioning, idempotency, atomic updates, payment failure, and reservation expiry.

This is an architecture exercise, not a production implementation or benchmark.

![Flash-sale queue-sharding architecture](architecture.svg)

## Problem statement

Assume a flash sale receives 15 nearly simultaneous requests for 10 units of one product. A single queue preserves a simple order, but one consumer can become a throughput bottleneck. Running several consumers improves throughput, but concurrent stock updates can oversell unless the inventory operation is coordinated.

The design should:

- absorb a burst without dropping accepted requests;
- distribute work across multiple queues and workers;
- prevent stock from becoming negative;
- avoid charging or reserving twice when a message is retried;
- return abandoned inventory after payment failure or timeout;
- make the fairness guarantee explicit rather than relying on server timestamps alone.

## Proposed architecture

1. **API gateway** validates the request, applies rate limits, and requires an idempotency key.
2. **Admission service** records a durable request ticket. A monotonic ticket can provide a clear ordering policy when strict fairness is required.
3. **Shard router** chooses a queue in constant time, for example `hash(request_id) mod shard_count`.
4. **FIFO shard queues** preserve order within each shard. They do not automatically provide one global FIFO order across all shards.
5. **Worker pool** consumes the shards concurrently. A retried message is safe because the idempotency key is checked before side effects.
6. **Inventory service** performs a single atomic conditional reservation: decrement only when available stock is greater than zero.
7. **Reservation store** records a short-lived hold before payment begins.
8. **Payment service** either confirms the order or triggers compensation. Failed or expired reservations release their unit back to inventory.

## Correctness boundary

Queue sharding is a scaling technique, not the mechanism that prevents overselling. Correctness depends on an atomic operation equivalent to:

```text
reserve(product_id, request_id):
    if request_id already has a result:
        return the stored result

    atomically:
        if available_stock == 0:
            return SOLD_OUT
        available_stock = available_stock - 1
        create PENDING reservation with an expiry time

    return RESERVED
```

The stock check and decrement must be one indivisible transaction, compare-and-set operation, or server-side script. Reading the counter and decrementing it in separate steps still permits a race condition.

## Request outcomes

### Successful purchase

1. The worker obtains an inventory reservation.
2. Payment succeeds before the reservation expires.
3. The reservation becomes a confirmed order.
4. A repeated message returns the stored result without charging again.

### Sold out

After 10 successful reservations, the atomic inventory operation rejects subsequent requests. Those requests receive a deterministic `SOLD_OUT` result; stock never falls below zero.

### Payment failure or timeout

The reservation changes from `PENDING` to `RELEASED`, and the inventory unit is returned atomically. A delayed payment callback must check the reservation state before attempting confirmation.

### Worker or message retry

The queue may provide at-least-once delivery. The idempotency record makes repeated processing safe, so exactly-once business effects do not depend on exactly-once message delivery.

## Fairness model

The design must choose and document its fairness rule:

- **Per-shard FIFO:** inexpensive and scalable, but there is no total order across shards.
- **Admission tickets:** a central or partitioned sequencer assigns a monotonic ticket before sharding. This provides a defensible global order but adds coordination.
- **Virtual waiting room:** requests are admitted in controlled batches before reaching the purchase queues. This is often easier to operate for very large launches.

Wall-clock timestamps from different machines are insufficient for strict microsecond ordering because distributed clocks can drift. This case study uses admission tickets when a global order is required.

## Data structures and algorithms

| Component | DSA concept | Typical cost |
| --- | --- | --- |
| FIFO shard | Queue / circular buffer | O(1) enqueue and dequeue |
| Shard router | Hashing | O(1) expected routing |
| Idempotency lookup | Hash table / indexed key-value store | O(1) expected lookup |
| Reservation expiry | Min-heap or time wheel | O(log n) heap insertion/removal |
| Available stock | Atomic counter or transactional row | O(1) logical update |

For `n` accepted requests and `s` evenly loaded shards, routing remains O(n), while the idealized processing work per shard is O(n / s). The system still needs backpressure because real traffic and product popularity rarely distribute perfectly.

## Invariants

- `available_stock >= 0` at all times.
- A request identifier has at most one final business outcome.
- A reservation is in exactly one state: `PENDING`, `CONFIRMED`, `RELEASED`, or `EXPIRED`.
- Confirming a reservation and releasing it are mutually exclusive.
- Every accepted message is either processed, retained for retry, or moved to a dead-letter queue with an observable reason.

## Operational considerations

- Monitor queue depth, oldest-message age, reservation expiry rate, payment latency, and sold-out response rate.
- Apply bounded retries with a dead-letter queue instead of retrying forever.
- Rebalance or add shards when queue age exceeds the service-level target.
- Protect the inventory service from becoming the next bottleneck.
- Load-test skewed traffic, duplicate delivery, worker crashes, delayed payment callbacks, and inventory-service failover.

## Limitations

- The diagram omits deployment, authentication, regional failover, and database-replication details.
- Hash-based sharding balances requests only when the chosen key has enough variety.
- Strict global fairness introduces coordination and can reduce maximum throughput.
- No performance figures are claimed because this repository does not include a runnable distributed implementation.

## Source provenance

This sanitized write-up is adapted from the supplied academic flash-sale case-study material. The architecture and terminology were revised for technical accuracy. The original PDF/PPTX, generated imagery, personal identifiers, and academic registration information are intentionally excluded.
