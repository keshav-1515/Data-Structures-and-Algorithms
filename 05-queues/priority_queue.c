/*
 * Array-based priority queue in which a smaller priority number is served first.
 * Source: New AI-assisted practice implementation (2026).
 * Complexity: Enqueue O(n); dequeue and peek O(1); display O(n).
 * Space complexity: O(capacity), with a maximum capacity of 100.
 */
#include <stdio.h>

#define MAX_CAPACITY 100

typedef struct {
    int value;
    int priority;
} QueueItem;

static int enqueue(QueueItem queue[], int *size, int capacity, int value, int priority) {
    int position;

    if (*size == capacity) {
        return 0;
    }

    /* Keep the highest-priority item at the end for constant-time removal. */
    position = *size;
    while (position > 0 && queue[position - 1].priority <= priority) {
        queue[position] = queue[position - 1];
        position--;
    }
    queue[position].value = value;
    queue[position].priority = priority;
    (*size)++;
    return 1;
}

static int dequeue(QueueItem queue[], int *size, QueueItem *removed) {
    if (*size == 0) {
        return 0;
    }
    *removed = queue[*size - 1];
    (*size)--;
    return 1;
}

static void displayQueue(const QueueItem queue[], int size) {
    if (size == 0) {
        printf("Priority queue is empty.\n");
        return;
    }

    printf("Items in service order (value, priority): ");
    for (int index = size - 1; index >= 0; index--) {
        printf("(%d, %d) ", queue[index].value, queue[index].priority);
    }
    printf("\n");
}

int main(void) {
    QueueItem queue[MAX_CAPACITY];
    int capacity;
    int size = 0;
    int choice;

    printf("Enter queue capacity (1-%d): ", MAX_CAPACITY);
    if (scanf("%d", &capacity) != 1 || capacity < 1 || capacity > MAX_CAPACITY) {
        printf("Invalid capacity.\n");
        return 1;
    }

    do {
        printf("\n1. Enqueue\n2. Dequeue\n3. Peek\n4. Display\n5. Exit\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input.\n");
            return 1;
        }

        if (choice == 1) {
            int value;
            int priority;
            printf("Enter value and priority: ");
            if (scanf("%d %d", &value, &priority) != 2) {
                printf("Invalid item.\n");
                return 1;
            }
            if (!enqueue(queue, &size, capacity, value, priority)) {
                printf("Priority queue is full.\n");
            }
        } else if (choice == 2) {
            QueueItem removed;
            if (dequeue(queue, &size, &removed)) {
                printf("Removed value %d with priority %d.\n", removed.value, removed.priority);
            } else {
                printf("Priority queue is empty.\n");
            }
        } else if (choice == 3) {
            if (size == 0) {
                printf("Priority queue is empty.\n");
            } else {
                printf("Next item: value %d, priority %d.\n",
                       queue[size - 1].value, queue[size - 1].priority);
            }
        } else if (choice == 4) {
            displayQueue(queue, size);
        } else if (choice != 5) {
            printf("Invalid choice.\n");
        }
    } while (choice != 5);

    return 0;
}
