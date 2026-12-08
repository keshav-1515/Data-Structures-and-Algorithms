# Data Structures and Algorithms in C

A structured collection of standalone C programs covering foundational data structures, algorithms, and problem-solving techniques. The repository combines recovered academic implementations with clearly identified AI-assisted practice implementations created to complete the study checklist.

## Learning objectives

- Implement core data structures directly in C.
- Compare iterative, recursive, greedy, dynamic-programming, backtracking, and branch-and-bound approaches.
- Practice memory management, input validation, and complexity analysis.
- Keep tested examples organized for future DSA revision.

## Topic navigation

| Topic | Folder | Programs | Focus |
| --- | --- | ---: | --- |
| Arrays | [`01-arrays`](01-arrays/) | 2 | One- and two-dimensional array operations |
| Pointers | [`02-pointers`](02-pointers/) | 1 | Dynamic allocation and pointer arithmetic |
| Linked lists | [`03-linked-lists`](03-linked-lists/) | 6 | Singly, doubly, circular, and polynomial lists |
| Stacks | [`04-stacks`](04-stacks/) | 4 | Stack operations and expression processing |
| Queues | [`05-queues`](05-queues/) | 4 | Linear, circular, double-ended, and priority queues |
| Recursion | [`06-recursion`](06-recursion/) | 1 | Recursive problem decomposition |
| Sorting | [`08-sorting`](08-sorting/) | 3 | Comparison-based sorting algorithms |
| Trees | [`09-trees`](09-trees/) | 4 | BST, AVL, rank queries, and expression trees |
| Graphs | [`10-graphs`](10-graphs/) | 4 | Traversal, shortest paths, and minimum spanning trees |
| Greedy algorithms | [`12-greedy-algorithms`](12-greedy-algorithms/) | 1 | Huffman coding |
| Dynamic programming | [`13-dynamic-programming`](13-dynamic-programming/) | 4 | Sequence, optimization, and state-space problems |
| Backtracking | [`14-backtracking`](14-backtracking/) | 1 | N-Queens |
| Branch and bound | [`15-branch-and-bound`](15-branch-and-bound/) | 2 | Assignment and subset-sum search |

## LeetCode interview practice

This separate Java section preserves original attempts alongside learned optimisations, with detailed reasoning for later interview revision.

| Problem | Difficulty | Original approach | Optimised approach | Documentation |
| --- | --- | --- | --- | --- |
| 11. Container With Most Water | Medium | Brute Force, O(n²) | Two Pointers, O(n) | [Revision guide](leetcode/0011-container-with-most-water/) |

## Implementations

Each source file is independently compilable and contains a short approach and complexity header. “Academic” means recovered from the supplied assessment archive with the original algorithm retained. “AI-assisted practice” means newly created for this repository and is not presented as independently completed academic work.

### Arrays and pointers

| Program | Approach | Time | Auxiliary space | Provenance |
| --- | --- | --- | --- | --- |
| [Array operations](01-arrays/array_operations.c) | Display, insert, delete, bubble sort, and linear search | O(n²) sort; O(n) other operations | O(1) | Academic |
| [Two-dimensional array operations](01-arrays/two_dimensional_array_operations.c) | Display, transpose, and row/column sums | O(rows × columns) | O(1) | AI-assisted practice |
| [Pointer operations](02-pointers/pointer_operations.c) | Pointer traversal, aggregation, and in-place reversal | O(n) | O(n) allocated array | AI-assisted practice |

### Linked lists

| Program | Approach | Time | Auxiliary space | Provenance |
| --- | --- | --- | --- | --- |
| [Singly linked list](03-linked-lists/singly_linked_list.c) | Positional insertion, deletion, and traversal | O(n) per positional operation | O(n) | Academic |
| [Circular singly linked list](03-linked-lists/circular_singly_linked_list.c) | Circular links with positional operations | O(n) | O(n) | Academic |
| [Circular doubly linked list](03-linked-lists/circular_doubly_linked_list.c) | Bidirectional circular traversal and updates | O(n) | O(n) | Academic |
| [Non-circular doubly linked list](03-linked-lists/non_circular_doubly_linked_list.c) | Bidirectional null-terminated list | O(n) | O(n) | AI-assisted practice |
| [Polynomial addition](03-linked-lists/polynomial_addition.c) | Sorted term lists merged by exponent | O(m + n) addition; O(m² + n²) input building | O(m + n) | AI-assisted practice |
| [Polynomial multiplication](03-linked-lists/polynomial_multiplication.c) | Multiply term pairs and merge equal exponents | O(m × n × p) worst case | O(m + n + p) | AI-assisted practice |

### Stacks and queues

| Program | Approach | Time | Auxiliary space | Provenance |
| --- | --- | --- | --- | --- |
| [Array stack](04-stacks/array_stack.c) | Fixed-capacity push, pop, peek, and display | O(1) operations; O(n) display | O(capacity) | Academic |
| [Balanced parentheses](04-stacks/balanced_parentheses.c) | Match `()`, `[]`, and `{}` with a stack | O(n) | O(n) | AI-assisted practice |
| [Infix to postfix](04-stacks/infix_to_postfix.c) | Operator stack and precedence rules | O(n) | O(n) | Academic |
| [Postfix evaluation](04-stacks/postfix_evaluation.c) | Operand stack for single-digit expressions | O(n) | O(n) | Academic |
| [Linear queue](05-queues/linear_queue.c) | Bounded array with front and rear indices | O(1) operations; O(n) display | O(capacity) | Academic |
| [Circular queue](05-queues/circular_queue.c) | Modulo-indexed bounded queue | O(1) operations; O(n) display | O(capacity) | Academic |
| [Circular deque](05-queues/circular_deque.c) | Insert and delete at both ends | O(1) operations; O(n) display | O(capacity) | Academic |
| [Priority queue](05-queues/priority_queue.c) | Sorted array; lower number means higher priority | O(n) enqueue; O(1) dequeue | O(capacity) | AI-assisted practice |

### Recursion and sorting

| Program | Approach | Time | Auxiliary space | Provenance |
| --- | --- | --- | --- | --- |
| [Tower of Hanoi](06-recursion/tower_of_hanoi.c) | Recursive transfer through an auxiliary peg | O(2ⁿ) | O(n) | AI-assisted practice |
| [Quick sort](08-sorting/quick_sort.c) | Lomuto partition with bounded recursion depth | O(n log n) average; O(n²) worst | O(log n) | AI-assisted practice |
| [Merge sort](08-sorting/merge_sort.c) | Divide, sort, and merge with reusable storage | O(n log n) | O(n) | AI-assisted practice |
| [Heap sort](08-sorting/heap_sort.c) | In-place max-heap construction and extraction | O(n log n) | O(log n) recursion | AI-assisted practice |

### Trees and graphs

| Program | Approach | Time | Auxiliary space | Provenance |
| --- | --- | --- | --- | --- |
| [Binary search tree](09-trees/binary_search_tree.c) | Insert, delete, search, and traversals | O(h) operations; O(n) traversal | O(h) recursion | Academic |
| [AVL tree](09-trees/avl_tree.c) | Height-balanced BST with rotations | O(log n) updates | O(n) nodes | Academic |
| [Expression tree](09-trees/expression_tree.c) | Build a tree from postfix input | O(n) | O(n) | AI-assisted practice |
| [Kth minimum and maximum in BST](09-trees/kth_minimum_maximum_bst.c) | Inorder and reverse-inorder rank queries | O(n) query; O(n²) worst-case build | O(n) | AI-assisted practice |
| [BFS and DFS](10-graphs/bfs_dfs.c) | Adjacency-matrix graph traversal | O(V²) | O(V²) matrix; O(V) traversal | Academic |
| [Unweighted shortest path](10-graphs/unweighted_shortest_path.c) | Breadth-first distances | O(V²) | O(V²) matrix; O(V) auxiliary | Academic |
| [Dijkstra](10-graphs/dijkstra.c) | Matrix-based minimum-distance selection | O(V²) | O(V²) matrix; O(V) auxiliary | Academic |
| [Prim MST](10-graphs/prim_mst.c) | Matrix-based minimum-key selection | O(V²) | O(V²) matrix; O(V) auxiliary | Academic |

### Greedy, dynamic programming, backtracking, and branch and bound

| Program | Approach | Time | Auxiliary space | Provenance |
| --- | --- | --- | --- | --- |
| [Huffman coding](12-greedy-algorithms/huffman_coding.c) | Frequency table and binary min-heap | O(n + k log k) | O(k) | AI-assisted practice |
| [Travelling salesman](13-dynamic-programming/travelling_salesman.c) | Bitmask dynamic programming | O(n² × 2ⁿ) | O(n × 2ⁿ) | Academic |
| [Matrix chain multiplication](13-dynamic-programming/matrix_chain_multiplication.c) | Bottom-up interval dynamic programming | O(n³) | O(n²) | AI-assisted practice |
| [Longest common subsequence](13-dynamic-programming/longest_common_subsequence.c) | DP table with sequence reconstruction | O(m × n) | O(m × n) | AI-assisted practice |
| [0/1 knapsack](13-dynamic-programming/knapsack_01.c) | Capacity DP with selected-item reconstruction | O(n × capacity) | O(n × capacity) | AI-assisted practice |
| [N-Queens](14-backtracking/n_queens.c) | Column-by-column backtracking with board scans | O(N² × N!) upper bound | O(N²) | Academic |
| [Job assignment](15-branch-and-bound/job_assignment.c) | Recursive assignment with cost pruning | O(n × n!) upper bound | O(n²) input; O(n) auxiliary | Academic |
| [Subset sum](15-branch-and-bound/subset_sum.c) | Include/exclude search with sum bounds | O(2ⁿ) worst case | O(n) | AI-assisted practice |

## Case studies

- [Flash-sale queue sharding](case-studies/flash-sale-queue-sharding/README.md) - a conceptual design connecting FIFO queues, hash-based sharding, idempotent workers, atomic inventory reservations, and payment-failure recovery.

## Compile and run

Use a C11-compatible compiler. From the repository root:

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic 08-sorting/merge_sort.c -o merge_sort
./merge_sort
```

On Windows with GCC:

```powershell
gcc -std=c11 -Wall -Wextra -Wpedantic 08-sorting/merge_sort.c -o merge_sort.exe
.\merge_sort.exe
```

Build outputs are intentionally excluded by [`.gitignore`](.gitignore).

## Testing and verification

All 37 C programs were compiled individually with GCC 6.3.0 in C11 mode on 30 November 2026. All 37 passed a representative smoke test, and all 18 AI-assisted practice programs passed an additional boundary or invalid-input test. One retained academic source has an unused-variable warning; the new implementations compile without warnings.

- [Verification report](docs/verification.md)
- [Sample inputs and expected outputs](docs/sample-tests.md)
- [Source inventory and provenance](docs/source-inventory.md)

## Limitations

- These are educational, interactive console programs rather than reusable libraries.
- Several recovered academic programs use fixed-size arrays and assume bounded, well-formed input. Their original algorithms were not broadly rewritten.
- Graph programs use adjacency matrices. Dijkstra treats zero as no edge and requires nonnegative represented weights; Prim assumes a connected graph.
- The recovered infix converter treats equal-precedence exponent operators as left-associative. The recovered postfix evaluator accepts single-digit operands and the four basic arithmetic operators.
- Exponential programs are intentionally limited to small inputs. The generated polynomial multiplication program also uses documented term, coefficient, and exponent limits to keep arithmetic within range.

## Source provenance

The public repository contains 19 recovered academic C implementations, 18 newly generated AI-assisted practice implementations, and one sanitized system-design case study. Every C file identifies its source category in its header. Private assessment documents, books, slide decks, archives, review-only variants, compiled binaries, and duplicate or empty files are excluded. See the [source inventory](docs/source-inventory.md) for the exact classification.

## Learning philosophy

**Start from Scratch.**
