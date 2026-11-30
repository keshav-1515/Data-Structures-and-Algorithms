/*
 * Non-circular doubly linked list with insertion, deletion, and traversal.
 * Source: New AI-assisted practice implementation (2026).
 * Complexity: End insertion and value deletion take O(n); traversal takes O(n).
 * Space complexity: O(n) for list nodes.
 */
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *previous;
    struct Node *next;
} Node;

static Node *createNode(int value) {
    Node *newNode = malloc(sizeof(*newNode));
    if (newNode == NULL) {
        return NULL;
    }
    newNode->data = value;
    newNode->previous = NULL;
    newNode->next = NULL;
    return newNode;
}

static int insertAtBeginning(Node **head, int value) {
    Node *newNode = createNode(value);
    if (newNode == NULL) {
        return 0;
    }

    newNode->next = *head;
    if (*head != NULL) {
        (*head)->previous = newNode;
    }
    *head = newNode;
    return 1;
}

static int insertAtEnd(Node **head, int value) {
    Node *newNode = createNode(value);
    Node *current;

    if (newNode == NULL) {
        return 0;
    }
    if (*head == NULL) {
        *head = newNode;
        return 1;
    }

    current = *head;
    while (current->next != NULL) {
        current = current->next;
    }
    current->next = newNode;
    newNode->previous = current;
    return 1;
}

static int deleteValue(Node **head, int value) {
    Node *current = *head;

    while (current != NULL && current->data != value) {
        current = current->next;
    }
    if (current == NULL) {
        return 0;
    }

    if (current->previous != NULL) {
        current->previous->next = current->next;
    } else {
        *head = current->next;
    }
    if (current->next != NULL) {
        current->next->previous = current->previous;
    }
    free(current);
    return 1;
}

static void displayForward(const Node *head) {
    printf("Forward: ");
    if (head == NULL) {
        printf("empty\n");
        return;
    }
    while (head != NULL) {
        printf("%d", head->data);
        printf(head->next == NULL ? "\n" : " <-> ");
        head = head->next;
    }
}

static void displayBackward(const Node *head) {
    const Node *tail = head;

    printf("Backward: ");
    if (tail == NULL) {
        printf("empty\n");
        return;
    }
    while (tail->next != NULL) {
        tail = tail->next;
    }
    while (tail != NULL) {
        printf("%d", tail->data);
        printf(tail->previous == NULL ? "\n" : " <-> ");
        tail = tail->previous;
    }
}

static void freeList(Node *head) {
    while (head != NULL) {
        Node *nextNode = head->next;
        free(head);
        head = nextNode;
    }
}

int main(void) {
    Node *head = NULL;
    int choice;

    do {
        int value;
        printf("\n1. Insert at beginning\n2. Insert at end\n");
        printf("3. Delete value\n4. Display forward\n5. Display backward\n6. Exit\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input.\n");
            freeList(head);
            return 1;
        }

        if (choice == 1 || choice == 2 || choice == 3) {
            printf("Enter value: ");
            if (scanf("%d", &value) != 1) {
                printf("Invalid value.\n");
                freeList(head);
                return 1;
            }
        }

        switch (choice) {
            case 1:
                if (!insertAtBeginning(&head, value)) {
                    printf("Memory allocation failed.\n");
                }
                break;
            case 2:
                if (!insertAtEnd(&head, value)) {
                    printf("Memory allocation failed.\n");
                }
                break;
            case 3:
                printf(deleteValue(&head, value) ? "Value deleted.\n" : "Value not found.\n");
                break;
            case 4:
                displayForward(head);
                break;
            case 5:
                displayBackward(head);
                break;
            case 6:
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice != 6);

    freeList(head);
    return 0;
}
