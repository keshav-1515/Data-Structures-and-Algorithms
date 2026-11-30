/*
 * Pointer operations on a dynamically allocated integer array.
 * Source: New AI-assisted practice implementation (2026).
 * Complexity: Input, display, sum, maximum, and reversal each take O(n) time.
 * Space complexity: O(n) for the dynamically allocated array.
 */
#include <stdio.h>
#include <stdlib.h>

static void reverseArray(int *values, int count) {
    int *left = values;
    int *right = values + count - 1;

    while (left < right) {
        int temporary = *left;
        *left = *right;
        *right = temporary;
        left++;
        right--;
    }
}

int main(void) {
    int count;
    int *values;
    long long sum = 0;
    int maximum;

    printf("Enter the number of elements: ");
    if (scanf("%d", &count) != 1 || count <= 0 || count > 1000) {
        printf("Element count must be between 1 and 1000.\n");
        return 1;
    }

    values = malloc((size_t)count * sizeof(*values));
    if (values == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    printf("Enter %d integers:\n", count);
    for (int *current = values; current < values + count; current++) {
        if (scanf("%d", current) != 1) {
            printf("Invalid integer input.\n");
            free(values);
            return 1;
        }
    }

    maximum = *values;
    printf("Values using pointer traversal: ");
    for (int *current = values; current < values + count; current++) {
        printf("%d ", *current);
        sum += *current;
        if (*current > maximum) {
            maximum = *current;
        }
    }

    printf("\nSum: %lld\n", sum);
    printf("Maximum: %d\n", maximum);

    reverseArray(values, count);
    printf("Reversed values: ");
    for (int *current = values; current < values + count; current++) {
        printf("%d ", *current);
    }
    printf("\n");

    free(values);
    return 0;
}
