/*
 * Bounded linear array queue.
 * Source: DSA ACCESSMENT 1.docx (extracted from supplied material).
 * Complexity: Enqueue/dequeue/peek O(1); display O(n); storage O(capacity).
 * Original algorithm retained; documentation added.
 */
#include <stdio.h>
int queue[1000], front = -1, rear = -1, limit;
void enqueue() {
    if (rear == limit - 1) {
        printf("QUEUE OVERFLOW!\n");
    }
    else if (front==-1 && rear==-1) {
        int x;
        printf("enter the number to enque");
        scanf("%d",&x);
        front = 0;
        rear =0;
        queue[rear]=x;
    }
    else {
        int x;
        printf("enter the number to enque");
        scanf("%d",&x);
        rear++;
        queue[rear]=x;
    }
}
void dequeue() {
    if (front == -1 && rear==-1) {
        printf("QUEUE UNDERFLOW\n");
    }
    else if(front==rear) {
        front=-1;
        rear=-1;
    }
    else {
        front++;
    }
}
void peek() {
    if (front == -1 && rear==-1) {
        printf("\nQueue is empty.\n");
    }
    else {
        printf("Front element is: %d\n", queue[front]);
    }
}
void display() {
    if (front == -1 && rear==-1) {
        printf("\nQueue is empty.\n");
    }
    else {
        for (int i = front; i <= rear; i++) {
            printf("%d ", queue[i]);
        }
    }
}
int main() {
    printf("Enter the Maximum Queue Size: ");
    scanf("%d", &limit);
    int choice;
    while (1) {
        printf("\n1. Enqueue (Insert)\n2. Dequeue (Delete)\n3. Peek\n4. Display\n5. Exit\nChoice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1: enqueue();
            break;
            case 2: dequeue();
            break;
            case 3: peek();
            break;
            case 4: display();
            break;
            case 5: printf("Exiting...\n");
            return 0;
            default: printf("Invalid choice!\n");
        }
    }
}
