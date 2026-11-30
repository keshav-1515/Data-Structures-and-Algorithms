/*
 * Balanced parentheses checker for (), [], and {} using an array stack.
 * Source: New AI-assisted practice implementation (2026).
 * Complexity: O(n) time and O(n) auxiliary space.
 * Assumption: Input is limited to 511 characters.
 */
#include <stdio.h>
#include <string.h>

#define MAX_LENGTH 512

static int isOpeningBracket(char character) {
    return character == '(' || character == '[' || character == '{';
}

static int bracketsMatch(char opening, char closing) {
    return (opening == '(' && closing == ')') ||
           (opening == '[' && closing == ']') ||
           (opening == '{' && closing == '}');
}

int main(void) {
    char expression[MAX_LENGTH];
    char stack[MAX_LENGTH];
    int top = -1;

    printf("Enter an expression: ");
    if (fgets(expression, sizeof(expression), stdin) == NULL) {
        printf("Unable to read the expression.\n");
        return 1;
    }
    if (strchr(expression, '\n') == NULL && !feof(stdin)) {
        printf("Expression is too long.\n");
        return 1;
    }

    for (int index = 0; expression[index] != '\0'; index++) {
        char current = expression[index];
        if (isOpeningBracket(current)) {
            stack[++top] = current;
        } else if (current == ')' || current == ']' || current == '}') {
            if (top < 0 || !bracketsMatch(stack[top], current)) {
                printf("The parentheses are not balanced.\n");
                return 0;
            }
            top--;
        }
    }

    printf(top == -1 ? "The parentheses are balanced.\n"
                     : "The parentheses are not balanced.\n");
    return 0;
}
