/*
 * Circular doubly linked list with forward and backward traversal.
 * Source: DSA2 avvessment2.docx (extracted from supplied material).
 * Complexity: O(n) positional operations/display; O(n) storage.
 * Original algorithm retained; documentation added.
 */
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* next;
    struct Node* prev;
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
            newNode->prev = *head;
        } else {
            printf("Invalid position\n");
            free(newNode);
        }
        return;
    }


    if (pos == 1) {
        struct Node* last = (*head)->prev;
        newNode->next = *head;
        newNode->prev = last;
        last->next = newNode;
        (*head)->prev = newNode;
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
    newNode->prev = temp;
    temp->next->prev = newNode;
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
        if (temp->next == *head) { // Only one node
            *head = NULL;
        } else {
            struct Node* last = temp->prev;
            *head = temp->next;
            last->next = *head;
            (*head)->prev = last;
        }
        free(temp);
        return;
    }


    for (int i = 1; i < pos; i++) {
        temp = temp->next;
        if (temp == *head) {
            printf("Invalid position\n");
            return;
        }
    }

    temp->prev->next = temp->next;
    temp->next->prev = temp->prev;
    free(temp);
}

void display(struct Node* head) {
    if (head == NULL) {
        printf("List is empty!\n");
        return;
    }

    int dir;
    printf("Direction (1: Forward, 2: Backward): ");
    scanf("%d", &dir);

    struct Node* temp = head;
    if (dir == 1) {
        printf("Forward Circle: ");
        do {
            printf("%d <-> ", temp->data);
            temp = temp->next;
        } while (temp != head);
        printf("(Head)\n");
    } else if (dir == 2) {
        printf("Backward Circle: ");
        temp = head->prev;
        struct Node* last = temp;
        do {
            printf("%d <-> ", temp->data);
            temp = temp->prev;
        } while (temp != last);
        printf("(Last Node)\n");
    } else {
        printf("Invalid choice!\n");
    }
}

int main() {
    struct Node* head = NULL;
    int choice, value, pos;

    while (1) {
        printf("\n--- CDLL Menu ---\n1. Insert\n2. Delete\n3. Display\n4. Exit\nChoice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                printf("Value and Position: ");
                scanf("%d %d", &value, &pos);
                insertAtPosition(&head, value, pos);
                break;
            case 2:
                printf("Position: ");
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
