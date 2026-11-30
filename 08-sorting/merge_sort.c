/*
 * Merge sort using one reusable temporary array.
 * Source: New AI-assisted practice implementation (2026).
 * Complexity: O(n log n) time and O(n) auxiliary space.
 */
#include <stdio.h>
#include <stdlib.h>

static void merge(int values[], int temporary[], int left, int middle, int right) {
    int first = left;
    int second = middle + 1;
    int destination = left;

    while (first <= middle && second <= right) {
        if (values[first] <= values[second]) {
            temporary[destination++] = values[first++];
        } else {
            temporary[destination++] = values[second++];
        }
    }
    while (first <= middle) {
        temporary[destination++] = values[first++];
    }
    while (second <= right) {
        temporary[destination++] = values[second++];
    }
    for (int index = left; index <= right; index++) {
        values[index] = temporary[index];
    }
}

static void mergeSort(int values[], int temporary[], int left, int right) {
    if (left < right) {
        int middle = left + (right - left) / 2;
        mergeSort(values, temporary, left, middle);
        mergeSort(values, temporary, middle + 1, right);
        merge(values, temporary, left, middle, right);
    }
}

int main(void) {
    int count;
    int *values;
    int *temporary;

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
    temporary = malloc((size_t)count * sizeof(*temporary));
    if (values == NULL || temporary == NULL) {
        printf("Memory allocation failed.\n");
        free(values);
        free(temporary);
        return 1;
    }

    printf("Enter %d integers:\n", count);
    for (int index = 0; index < count; index++) {
        if (scanf("%d", &values[index]) != 1) {
            printf("Invalid integer input.\n");
            free(values);
            free(temporary);
            return 1;
        }
    }

    mergeSort(values, temporary, 0, count - 1);
    printf("Sorted array: ");
    for (int index = 0; index < count; index++) {
        printf("%d ", values[index]);
    }
    printf("\n");

    free(values);
    free(temporary);
    return 0;
}
