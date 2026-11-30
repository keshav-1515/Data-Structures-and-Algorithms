/*
 * Array-based stack: push, pop, peek and display.
 * Source: DSA ACCESSMENT 1.docx (extracted from supplied material).
 * Complexity: Push/pop/peek O(1); display O(n); storage O(capacity).
 * Original algorithm retained; documentation added.
 */
#include <stdio.h>
int stack[1000], top = -1, capacity;
void push() {
    if (top >= capacity - 1) {
        printf("STACK OVERFLOW!\n");
    }
    else {
        int val;
        printf("Enter value to push: ");
        scanf("%d", &val);
        top++;
        stack[top] = val;
    }
}
void pop() {
    if (top == -1) {
        printf("STACK UNDERFLOW!\n");
    }
    else {
        top--;
    }
}
void peek() {
    if (top == -1) {
        printf("Stack is empty.\n");
    }
    else {
        printf("Top element is: %d\n", stack[top]);
    }
}
void display() {
    if (top == -1) {
        printf("Stack is empty.\n");
    }
    else {
        printf("Stack Elements:\n");
        for (int i = top; i >= 0; i--) {
            printf("%d\n", stack[i]);
        }
    }
}
int main() {
    printf("Enter the Maximum Stack Size: ");
    scanf("%d", &capacity);
    int choice;
    while (1) {
        printf("\n1. Push\n2. Pop\n3. Peek\n4. Display\n5. Exit\nChoice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1: push();
            break;
            case 2: pop();
            break;
            case 3: peek();
            break;
            case 4: display();
            break;
            case 5: return 0;
            default: printf("Invalid choice!\n");
        }
    }
    return 0;
}
