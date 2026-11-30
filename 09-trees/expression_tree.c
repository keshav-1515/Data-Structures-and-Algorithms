/*
 * Expression tree built from a postfix expression with single-character operands.
 * Source: New AI-assisted practice implementation (2026).
 * Complexity: O(n) time and O(n) space for the stack and tree.
 * Supported binary operators: +, -, *, /, and ^.
 */
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 512

typedef struct TreeNode {
    char value;
    struct TreeNode *left;
    struct TreeNode *right;
} TreeNode;

static int isOperator(char character) {
    return character == '+' || character == '-' || character == '*' ||
           character == '/' || character == '^';
}

static TreeNode *createNode(char value, TreeNode *left, TreeNode *right) {
    TreeNode *node = malloc(sizeof(*node));
    if (node == NULL) {
        return NULL;
    }
    node->value = value;
    node->left = left;
    node->right = right;
    return node;
}

static void freeTree(TreeNode *root) {
    if (root != NULL) {
        freeTree(root->left);
        freeTree(root->right);
        free(root);
    }
}

static TreeNode *buildExpressionTree(const char *postfix, int *valid) {
    TreeNode *stack[MAX_LENGTH];
    int top = -1;

    for (int index = 0; postfix[index] != '\0'; index++) {
        char current = postfix[index];
        TreeNode *node;

        if (isspace((unsigned char)current)) {
            continue;
        }
        if (isalnum((unsigned char)current)) {
            node = createNode(current, NULL, NULL);
        } else if (isOperator(current)) {
            TreeNode *left;
            TreeNode *right;
            if (top < 1) {
                *valid = 0;
                while (top >= 0) {
                    freeTree(stack[top--]);
                }
                return NULL;
            }
            right = stack[top--];
            left = stack[top--];
            node = createNode(current, left, right);
            if (node == NULL) {
                freeTree(left);
                freeTree(right);
            }
        } else {
            *valid = 0;
            while (top >= 0) {
                freeTree(stack[top--]);
            }
            return NULL;
        }

        if (node == NULL) {
            *valid = 0;
            while (top >= 0) {
                freeTree(stack[top--]);
            }
            return NULL;
        }
        stack[++top] = node;
    }

    if (top != 0) {
        *valid = 0;
        while (top >= 0) {
            freeTree(stack[top--]);
        }
        return NULL;
    }
    *valid = 1;
    return stack[0];
}

static void displayInfix(const TreeNode *root) {
    if (root == NULL) {
        return;
    }
    if (isOperator(root->value)) {
        printf("(");
    }
    displayInfix(root->left);
    printf("%c", root->value);
    displayInfix(root->right);
    if (isOperator(root->value)) {
        printf(")");
    }
}

static void displayPrefix(const TreeNode *root) {
    if (root != NULL) {
        printf("%c", root->value);
        displayPrefix(root->left);
        displayPrefix(root->right);
    }
}

int main(void) {
    char postfix[MAX_LENGTH];
    TreeNode *root;
    int valid;

    printf("Enter a postfix expression: ");
    if (fgets(postfix, sizeof(postfix), stdin) == NULL ||
        (strchr(postfix, '\n') == NULL && !feof(stdin))) {
        printf("Unable to read the expression or input is too long.\n");
        return 1;
    }

    root = buildExpressionTree(postfix, &valid);
    if (!valid) {
        printf("Invalid postfix expression.\n");
        return 1;
    }

    printf("Infix expression: ");
    displayInfix(root);
    printf("\nPrefix expression: ");
    displayPrefix(root);
    printf("\n");

    freeTree(root);
    return 0;
}
