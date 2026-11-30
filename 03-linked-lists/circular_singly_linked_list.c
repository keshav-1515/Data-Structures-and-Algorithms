/*
 * Circular singly linked list (source heading says Doubly Linked List).
 * Source: DSA2 avvessment2.docx (extracted from supplied material).
 * Complexity: O(n) positional operations/display; O(n) storage.
 * Original algorithm retained; documentation added.
 */
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* next;
};


void insertAtPosition(struct Node** head, int val, int pos) {
    if (pos < 1) {
        printf("Invalid position\n");
        return;
    }

    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = val;


    if (*head == NULL) {
        if (pos == 1) {
            *head = newNode;
            newNode->next = *head;
        } else {
            printf("Invalid position\n");
            free(newNode);
        }
        return;
    }


    if (pos == 1) {
        struct Node* temp = *head;
        while (temp->next != *head) {
            temp = temp->next;
        }
        newNode->next = *head;
        temp->next = newNode;
        *head = newNode;
        return;
    }


    struct Node* temp = *head;
    for (int i = 1; i < pos - 1; i++) {
        temp = temp->next;
        if (temp == *head) {
            printf("Invalid position\n");
            free(newNode);
            return;
        }
    }

    newNode->next = temp->next;
    temp->next = newNode;
}


void deleteAtPosition(struct Node** head, int pos) {
    if (*head == NULL || pos < 1) {
        if (*head == NULL) printf("List is empty!\n");
        else printf("Invalid position\n");
        return;
    }

    struct Node* temp = *head;


    if (pos == 1) {
        if (temp->next == *head) { // Only one node in list
            *head = NULL;
            free(temp);
        } else {
            struct Node* last = *head;
            while (last->next != *head) {
                last = last->next;
            }
            *head = (*head)->next;
            last->next = *head;
            free(temp);
        }
        return;
    }


    struct Node* prev = NULL;
    for (int i = 1; i < pos; i++) {
        prev = temp;
        temp = temp->next;
        if (temp == *head) { // Looped back to start
            printf("Invalid position\n");
            return;
        }
    }

    prev->next = temp->next;
    free(temp);
}


void display(struct Node* head) {
    if (head == NULL) {
        printf("List is empty!\n");
        return;
    }
    struct Node* temp = head;
    do {
        printf("%d -> ", temp->data);
        temp = temp->next;
    } while (temp != head);
    printf("(Head)\n");
}

int main() {
    struct Node* head = NULL;
    int choice, value, pos;

    while (1) {
        printf("\n--- Circular Menu ---\n");
        printf("1. Insert\n2. Delete\n3. Display\n4. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter value and position: ");
                scanf("%d %d", &value, &pos);
                insertAtPosition(&head, value, pos);
                break;
            case 2:
                printf("Enter position to delete: ");
                scanf("%d", &pos);
                deleteAtPosition(&head, pos);
                break;
            case 3:
                display(head);
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice!\n");
        }
    }
    return 0;
}
