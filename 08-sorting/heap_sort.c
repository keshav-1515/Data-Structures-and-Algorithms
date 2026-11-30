/*
 * Heap sort using an in-place max heap.
 * Source: New AI-assisted practice implementation (2026).
 * Complexity: O(n log n) time and O(log n) recursion stack space.
 */
#include <stdio.h>
#include <stdlib.h>

static void swap(int *first, int *second) {
    int temporary = *first;
    *first = *second;
    *second = temporary;
}

static void heapify(int values[], int count, int root) {
    int largest = root;
    int leftChild = 2 * root + 1;
    int rightChild = 2 * root + 2;

    if (leftChild < count && values[leftChild] > values[largest]) {
        largest = leftChild;
    }
    if (rightChild < count && values[rightChild] > values[largest]) {
        largest = rightChild;
    }
    if (largest != root) {
        swap(&values[root], &values[largest]);
        heapify(values, count, largest);
    }
}

static void heapSort(int values[], int count) {
    for (int root = count / 2 - 1; root >= 0; root--) {
        heapify(values, count, root);
    }
    for (int end = count - 1; end > 0; end--) {
        swap(&values[0], &values[end]);
        heapify(values, end, 0);
    }
}

int main(void) {
    int count;
    int *values;

    printf("Enter number of elements: ");
    if (scanf("%d", &count) != 1 || count < 0 || count > 1000000) {
        printf("Element count must be between 0 and 1000000.\n");
        return 1;
    }
    if (count == 0) {
        printf("Sorted array is empty.\n");
        return 0;
    }

    values = malloc((size_t)count * sizeof(*values));
    if (values == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    printf("Enter %d integers:\n", count);
    for (int index = 0; index < count; index++) {
        if (scanf("%d", &values[index]) != 1) {
            printf("Invalid integer input.\n");
            free(values);
            return 1;
        }
    }

    heapSort(values, count);
    printf("Sorted array: ");
    for (int index = 0; index < count; index++) {
        printf("%d ", values[index]);
    }
    printf("\n");

    free(values);
    return 0;
}
