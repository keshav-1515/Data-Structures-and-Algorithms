/*
 * Circular array queue using modulo indexing.
 * Source: DSA ACCESSMENT 1.docx (extracted from supplied material).
 * Complexity: Enqueue/dequeue O(1); display O(n); storage O(capacity).
 * Original algorithm retained; documentation added.
 */
#include <stdio.h>
#define MAX 5
int queue[MAX];
int front = -1, rear = -1;
void enqueue() {
    int data;
    if ((rear + 1) % MAX == front) {
        printf("Queue is Full\n");
        return;
    }
    printf("Enter element: ");
    scanf("%d", &data);
    if (front == -1) front = 0;
    rear = (rear + 1) % MAX;
    queue[rear] = data;
    printf("Inserted successfully\n");
}
void dequeue() {
    if (front == -1) {
        printf("Queue is Empty\n");
        return;
    }
    printf("Deleted element: %d\n", queue[front]);
    if (front == rear) front = rear = -1;
    else front = (front + 1) % MAX;
}
void display() {
    int i;
    if (front == -1) {
        printf("Queue is Empty\n");
        return;
    }
    printf("Queue elements: ");
    i = front;
    while (1) {
        printf("%d ", queue[i]);
        if (i == rear) break;
        i = (i + 1) % MAX;
    }
    printf("\n");
}
int main() {
    int c;
    while (1) {
        printf("\n1.Enqueue\n2.Dequeue\n3.Display\n4.Exit\n");
        printf("Enter choice: ");
        scanf("%d", &c);
        switch (c) {
            case 1: enqueue();
            break;
            case 2: dequeue();
            break;
            case 3: display();
            break;
            case 4: return 0;
            default: printf("Invalid choice\n");
        }
    }
}
