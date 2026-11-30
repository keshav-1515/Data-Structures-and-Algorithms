/*
 * Backtracking to find one N-Queens placement.
 * Source: Assessment 3.docx (extracted from supplied material).
 * Complexity: Conservative O(N²·N!) upper bound with board scans; O(N²) board plus O(N) recursion.
 * Original algorithm retained; documentation added.
 */
#include <stdio.h>
#include <stdbool.h>

int N;

bool isSafe(int board[20][20], int row, int col) {
    int i, j;

    for (i = 0; i < col; i++)
        if (board[row][i])
            return false;

    for (i = row, j = col; i >= 0 && j >= 0; i--, j--)
        if (board[i][j])
            return false;

    for (i = row, j = col; j >= 0 && i < N; i++, j--)
        if (board[i][j])
            return false;

    return true;
}

bool solveNQUtil(int board[20][20], int col) {
    if (col >= N)
        return true;

    for (int i = 0; i < N; i++) {
        if (isSafe(board, i, col)) {
            board[i][col] = 1;

            if (solveNQUtil(board, col + 1))
                return true;

            board[i][col] = 0;
        }
    }

    return false;
}

int main() {
    printf("Enter N: ");
    if (scanf("%d", &N) != 1) return 0;

    int board[20][20];

    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 20; j++) {
            board[i][j] = 0;
        }
    }

    if (solveNQUtil(board, 0) == false) {
        printf("No solution exists\n");
        return 0;
    }

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (board[i][j])
                printf(" Q ");
            else
                printf(" . ");
        }
        printf("\n");
    }

    return 0;
}
