/*
 * Circular double-ended queue.
 * Source: DSA ACCESSMENT 1.docx (extracted from supplied material).
 * Complexity: Insert/delete O(1); display O(n); storage O(capacity).
 * Original algorithm retained; documentation added.
 */
#include <stdio.h>
#include <stdlib.h>
// Function to check if the Deque is full
int isFull(int front, int rear, int size) {
    return ((front == 0 && rear == size - 1) || (front == rear + 1));
}
// Function to check if the Deque is empty
int isEmpty(int front) {
    return (front == -1);
}
// 1. Insert at Front
void insertFront(int arr[], int *front, int *rear, int size, int val) {
    if (isFull(*front, *rear, size)) {
        printf("Overflow! Cannot insert %d at front.\n", val);
        return;
    }
    if (*front == -1) {
        // Empty case
        *front = 0;
        *rear = 0;
    }
    else if (*front == 0) {
        // Wrap around
        *front = size - 1;
    }
    else {
        *front = *front - 1;
    }
    arr[*front] = val;
    printf("Inserted %d at front.\n", val);
}
// 2. Insert at Rear
void insertRear(int arr[], int *front, int *rear, int size, int val) {
    if (isFull(*front, *rear, size)) {
        printf("Overflow! Cannot insert %d at rear.\n", val);
        return;
    }
    if (*front == -1) {
        *front = 0;
        *rear = 0;
    }
    else if (*rear == size - 1) {
        // Wrap around
        *rear = 0;
    }
    else {
        *rear = *rear + 1;
    }
    arr[*rear] = val;
    printf("Inserted %d at rear.\n", val);
}
// 3. Delete from Front
void deleteFront(int arr[], int *front, int *rear, int size) {
    if (isEmpty(*front)) {
        printf("Underflow! Deque is empty.\n");
        return;
    }
    printf("Deleted %d from front.\n", arr[*front]);
    if (*front == *rear) {
        // Last element reset
        *front = -1;
        *rear = -1;
    }
    else if (*front == size - 1) {
        // Wrap around
        *front = 0;
    }
    else {
        *front = *front + 1;
    }
}
// 4. Delete from Rear
void deleteRear(int arr[], int *front, int *rear, int size) {
    if (isEmpty(*front)) {
        printf("Underflow! Deque is empty.\n");
        return;
    }
    printf("Deleted %d from rear.\n", arr[*rear]);
    if (*front == *rear) {
        // Last element reset
        *front = -1;
        *rear = -1;
    }
    else if (*rear == 0) {
        // Wrap around
        *rear = size - 1;
    }
    else {
        *rear = *rear - 1;
    }
}
void display(int arr[], int front, int rear, int size) {
    if (isEmpty(front)) {
        printf("Deque is empty.\n");
        return;
    }
    printf("Deque elements: ");
    int i = front;
    while (1) {
        printf("%d ", arr[i]);
        if (i == rear) break;
        i = (i + 1) % size;
    }
    printf("\n");
}
int main() {
    int size, choice, val;
    int front = -1, rear = -1;
    printf("Enter the size of the Deque: ");
    scanf("%d", &size);
    // Dynamic memory allocation based on user size
    int *arr = (int *)malloc(size * sizeof(int));
    while (1) {
        printf("\n1.InsertFront 2.InsertRear 3.DeleteFront 4.DeleteRear 5.Display 6.Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1: printf("Enter value: ");
            scanf("%d", &val);
            insertFront(arr, &front, &rear, size, val);
            break;
            case 2: printf("Enter value: ");
            scanf("%d", &val);
            insertRear(arr, &front, &rear, size, val);
            break;
            case 3: deleteFront(arr, &front, &rear, size);
            break;
            case 4: deleteRear(arr, &front, &rear, size);
            break;
            case 5: display(arr, front, rear, size);
            break;
            case 6: free(arr);
            exit(0);
            default: printf("Invalid choice!\n");
        }
    }
    return 0;
}
