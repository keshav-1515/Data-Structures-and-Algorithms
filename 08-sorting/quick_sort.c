/*
 * Quick sort using the Lomuto partition scheme.
 * Source: New AI-assisted practice implementation (2026).
 * Complexity: Average O(n log n), worst O(n²); O(log n) recursion space because
 * the smaller partition is processed recursively.
 */
#include <stdio.h>
#include <stdlib.h>

static void swap(int *first, int *second) {
    int temporary = *first;
    *first = *second;
    *second = temporary;
}

static int partition(int values[], int low, int high) {
    int pivot = values[high];
    int smallerIndex = low - 1;

    for (int current = low; current < high; current++) {
        if (values[current] <= pivot) {
            smallerIndex++;
            swap(&values[smallerIndex], &values[current]);
        }
    }
    swap(&values[smallerIndex + 1], &values[high]);
    return smallerIndex + 1;
}

static void quickSort(int values[], int low, int high) {
    while (low < high) {
        int pivotIndex = partition(values, low, high);
        if (pivotIndex - low < high - pivotIndex) {
            quickSort(values, low, pivotIndex - 1);
            low = pivotIndex + 1;
        } else {
            quickSort(values, pivotIndex + 1, high);
            high = pivotIndex - 1;
        }
    }
}

int main(void) {
    int count;
    int *values;

    printf("Enter number of elements: ");
    if (scanf("%d", &count) != 1 || count < 0 || count > 100000) {
        printf("Element count must be between 0 and 100000.\n");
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

    quickSort(values, 0, count - 1);
    printf("Sorted array: ");
    for (int index = 0; index < count; index++) {
        printf("%d ", values[index]);
    }
    printf("\n");

    free(values);
    return 0;
}
