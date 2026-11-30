/*
 * Kth minimum and maximum values in a binary search tree.
 * Source: New AI-assisted practice implementation (2026).
 * Complexity: Insertion O(h) each and each rank query O(n); worst-case build O(n²).
 * Space complexity: O(n) for nodes and O(h) recursion stack.
 */
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int value;
    struct Node *left;
    struct Node *right;
} Node;

static Node *createNode(int value) {
    Node *node = malloc(sizeof(*node));
    if (node != NULL) {
        node->value = value;
        node->left = NULL;
        node->right = NULL;
    }
    return node;
}

static Node *insert(Node *root, int value, int *inserted) {
    if (root == NULL) {
        Node *node = createNode(value);
        *inserted = node != NULL ? 1 : -1;
        return node;
    }
    if (value < root->value) {
        root->left = insert(root->left, value, inserted);
    } else if (value > root->value) {
        root->right = insert(root->right, value, inserted);
    } else {
        *inserted = 0;
    }
    return root;
}

static int findKthMinimum(const Node *root, int target, int *visited, int *result) {
    if (root == NULL) {
        return 0;
    }
    if (findKthMinimum(root->left, target, visited, result)) {
        return 1;
    }
    (*visited)++;
    if (*visited == target) {
        *result = root->value;
        return 1;
    }
    return findKthMinimum(root->right, target, visited, result);
}

static int findKthMaximum(const Node *root, int target, int *visited, int *result) {
    if (root == NULL) {
        return 0;
    }
    if (findKthMaximum(root->right, target, visited, result)) {
        return 1;
    }
    (*visited)++;
    if (*visited == target) {
        *result = root->value;
        return 1;
    }
    return findKthMaximum(root->left, target, visited, result);
}

static void freeTree(Node *root) {
    if (root != NULL) {
        freeTree(root->left);
        freeTree(root->right);
        free(root);
    }
}

static const char *ordinalSuffix(int number) {
    int lastTwoDigits = number % 100;
    if (lastTwoDigits >= 11 && lastTwoDigits <= 13) {
        return "th";
    }
    switch (number % 10) {
        case 1:
            return "st";
        case 2:
            return "nd";
        case 3:
            return "rd";
        default:
            return "th";
    }
}

int main(void) {
    Node *root = NULL;
    int inputCount;
    int uniqueCount = 0;
    int k;

    printf("Enter number of values: ");
    if (scanf("%d", &inputCount) != 1 || inputCount <= 0 || inputCount > 10000) {
        printf("Value count must be between 1 and 10000.\n");
        return 1;
    }

    printf("Enter %d integer values:\n", inputCount);
    for (int index = 0; index < inputCount; index++) {
        int value;
        int inserted;
        if (scanf("%d", &value) != 1) {
            printf("Invalid integer input.\n");
            freeTree(root);
            return 1;
        }
        root = insert(root, value, &inserted);
        if (inserted == -1) {
            printf("Memory allocation failed.\n");
            freeTree(root);
            return 1;
        }
        if (inserted) {
            uniqueCount++;
        }
    }

    printf("Enter k (1-%d): ", uniqueCount);
    if (scanf("%d", &k) != 1 || k < 1 || k > uniqueCount) {
        printf("Invalid value of k.\n");
        freeTree(root);
        return 1;
    }

    {
        int visited = 0;
        int result;
        findKthMinimum(root, k, &visited, &result);
        printf("%d%s minimum: %d\n", k, ordinalSuffix(k), result);
    }
    {
        int visited = 0;
        int result;
        findKthMaximum(root, k, &visited, &result);
        printf("%d%s maximum: %d\n", k, ordinalSuffix(k), result);
    }

    freeTree(root);
    return 0;
}
