/*
 * Two-dimensional array operations: display, transpose, and row/column sums.
 * Source: New AI-assisted practice implementation (2026).
 * Complexity: Each operation takes O(rows * columns) time; O(1) auxiliary space.
 * Assumption: The matrix has at most 10 rows and 10 columns.
 */
#include <stdio.h>

#define MAX_SIZE 10

static void displayMatrix(int matrix[][MAX_SIZE], int rows, int columns) {
    printf("Matrix:\n");
    for (int row = 0; row < rows; row++) {
        for (int column = 0; column < columns; column++) {
            printf("%d ", matrix[row][column]);
        }
        printf("\n");
    }
}

static void displayTranspose(int matrix[][MAX_SIZE], int rows, int columns) {
    printf("Transpose:\n");
    for (int column = 0; column < columns; column++) {
        for (int row = 0; row < rows; row++) {
            printf("%d ", matrix[row][column]);
        }
        printf("\n");
    }
}

static void displaySums(int matrix[][MAX_SIZE], int rows, int columns) {
    printf("Row sums: ");
    for (int row = 0; row < rows; row++) {
        long long sum = 0;
        for (int column = 0; column < columns; column++) {
            sum += matrix[row][column];
        }
        printf("%lld ", sum);
    }

    printf("\nColumn sums: ");
    for (int column = 0; column < columns; column++) {
        long long sum = 0;
        for (int row = 0; row < rows; row++) {
            sum += matrix[row][column];
        }
        printf("%lld ", sum);
    }
    printf("\n");
}

int main(void) {
    int matrix[MAX_SIZE][MAX_SIZE];
    int rows;
    int columns;

    printf("Enter rows and columns (1-%d): ", MAX_SIZE);
    if (scanf("%d %d", &rows, &columns) != 2 ||
        rows < 1 || rows > MAX_SIZE || columns < 1 || columns > MAX_SIZE) {
        printf("Invalid matrix dimensions.\n");
        return 1;
    }

    printf("Enter %d matrix elements:\n", rows * columns);
    for (int row = 0; row < rows; row++) {
        for (int column = 0; column < columns; column++) {
            if (scanf("%d", &matrix[row][column]) != 1) {
                printf("Invalid matrix element.\n");
                return 1;
            }
        }
    }

    displayMatrix(matrix, rows, columns);
    displayTranspose(matrix, rows, columns);
    displaySums(matrix, rows, columns);
    return 0;
}
