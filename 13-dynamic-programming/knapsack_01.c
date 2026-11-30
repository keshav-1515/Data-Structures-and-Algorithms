/*
 * 0/1 knapsack using bottom-up dynamic programming with item reconstruction.
 * Source: New AI-assisted practice implementation (2026).
 * Complexity: O(n * capacity) time and O(n * capacity) auxiliary space.
 * Assumption: Capacity is at most 10000 and item values are nonnegative.
 */
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 100
#define MAX_CAPACITY 10000

int main(void) {
    int itemCount;
    int capacity;
    int *weights;
    int *values;
    long long *table;

    printf("Enter number of items (1-%d): ", MAX_ITEMS);
    if (scanf("%d", &itemCount) != 1 || itemCount < 1 || itemCount > MAX_ITEMS) {
        printf("Invalid item count.\n");
        return 1;
    }
    printf("Enter knapsack capacity (0-%d): ", MAX_CAPACITY);
    if (scanf("%d", &capacity) != 1 || capacity < 0 || capacity > MAX_CAPACITY) {
        printf("Invalid capacity.\n");
        return 1;
    }

    weights = malloc((size_t)itemCount * sizeof(*weights));
    values = malloc((size_t)itemCount * sizeof(*values));
    table = calloc((size_t)(itemCount + 1) * (capacity + 1), sizeof(*table));
    if (weights == NULL || values == NULL || table == NULL) {
        printf("Memory allocation failed.\n");
        free(weights);
        free(values);
        free(table);
        return 1;
    }

    printf("Enter weight and value for each item:\n");
    for (int item = 0; item < itemCount; item++) {
        if (scanf("%d %d", &weights[item], &values[item]) != 2 ||
            weights[item] <= 0 || values[item] < 0) {
            printf("Weights must be positive and values must be nonnegative.\n");
            free(weights);
            free(values);
            free(table);
            return 1;
        }
    }

#define VALUE(item, weight) table[(size_t)(item) * (capacity + 1) + (weight)]
    for (int item = 1; item <= itemCount; item++) {
        for (int currentCapacity = 0; currentCapacity <= capacity; currentCapacity++) {
            VALUE(item, currentCapacity) = VALUE(item - 1, currentCapacity);
            if (weights[item - 1] <= currentCapacity) {
                long long included = values[item - 1] +
                    VALUE(item - 1, currentCapacity - weights[item - 1]);
                if (included > VALUE(item, currentCapacity)) {
                    VALUE(item, currentCapacity) = included;
                }
            }
        }
    }

    printf("Maximum value: %lld\n", VALUE(itemCount, capacity));
    printf("Selected item numbers: ");
    {
        int currentCapacity = capacity;
        int selected = 0;
        for (int item = itemCount; item > 0; item--) {
            if (VALUE(item, currentCapacity) != VALUE(item - 1, currentCapacity)) {
                printf("%d ", item);
                currentCapacity -= weights[item - 1];
                selected = 1;
            }
        }
        if (!selected) {
            printf("none");
        }
    }
    printf("\n");

    free(weights);
    free(values);
    free(table);
    return 0;
}
