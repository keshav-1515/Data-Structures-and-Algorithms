/*
 * Longest common subsequence using a dynamic programming table.
 * Source: New AI-assisted practice implementation (2026).
 * Complexity: O(m * n) time and O(m * n) auxiliary space.
 * Assumption: Each input string is limited to 500 characters.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 501

static void removeNewline(char text[]) {
    text[strcspn(text, "\n")] = '\0';
}

int main(void) {
    char first[MAX_LENGTH];
    char second[MAX_LENGTH];
    size_t firstLength;
    size_t secondLength;
    int *table;
    char *subsequence;

    printf("Enter first string: ");
    if (fgets(first, sizeof(first), stdin) == NULL ||
        (strchr(first, '\n') == NULL && !feof(stdin))) {
        printf("First string is too long or unavailable.\n");
        return 1;
    }
    printf("Enter second string: ");
    if (fgets(second, sizeof(second), stdin) == NULL ||
        (strchr(second, '\n') == NULL && !feof(stdin))) {
        printf("Second string is too long or unavailable.\n");
        return 1;
    }

    removeNewline(first);
    removeNewline(second);
    firstLength = strlen(first);
    secondLength = strlen(second);

    table = calloc((firstLength + 1) * (secondLength + 1), sizeof(*table));
    if (table == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }

#define CELL(row, column) table[(row) * (secondLength + 1) + (column)]
    for (size_t row = 1; row <= firstLength; row++) {
        for (size_t column = 1; column <= secondLength; column++) {
            if (first[row - 1] == second[column - 1]) {
                CELL(row, column) = CELL(row - 1, column - 1) + 1;
            } else {
                CELL(row, column) = CELL(row - 1, column) > CELL(row, column - 1)
                    ? CELL(row - 1, column)
                    : CELL(row, column - 1);
            }
        }
    }

    subsequence = malloc((size_t)CELL(firstLength, secondLength) + 1);
    if (subsequence == NULL) {
        printf("Memory allocation failed.\n");
        free(table);
        return 1;
    }

    {
        size_t row = firstLength;
        size_t column = secondLength;
        int position = CELL(firstLength, secondLength);
        subsequence[position] = '\0';

        while (row > 0 && column > 0) {
            if (first[row - 1] == second[column - 1]) {
                subsequence[--position] = first[row - 1];
                row--;
                column--;
            } else if (CELL(row - 1, column) >= CELL(row, column - 1)) {
                row--;
            } else {
                column--;
            }
        }
    }

    printf("LCS length: %d\n", CELL(firstLength, secondLength));
    printf("Longest common subsequence: %s\n", subsequence);

    free(subsequence);
    free(table);
    return 0;
}
