/*
 * Array operations: display, insert, delete, bubble sort and linear search.
 * Source: DSA ACCESSMENT 1.docx (extracted from supplied material).
 * Complexity: Insert/delete/search O(n); sort O(n²); O(1) auxiliary space.
 * Original algorithm retained; documentation added.
 */
#include <stdio.h>
int a[1000];
int limit = 0;
int size = 0;
void display() {
    if (size == 0) {
        printf("Array is empty.\n");
        return;
    }
    printf("\nCurrent Array: ");
    for (int i = 0; i < size; i++) printf("%d ", a[i]);
    printf("\n");
}
void insert() {
    if (size >= limit) {
        printf("\nResult: OVERFLOW! Limit is %d.\n", limit);
        return;
    }
    int pos, num;
    printf("\nEnter position (1 to %d) and value: ", size + 1);
    scanf("%d %d", &pos, &num);
    if (pos < 1 || pos > size + 1) {
        printf("Result: INVALID POSITION!\n");
    }
    else {
        for (int i = size; i >= pos; i--) a[i] = a[i - 1];
        a[pos - 1] = num;
        size++;
        printf("Inserted successfully!\n");
    }
}
void deletion() {
    if (size <= 0) {
        printf("\nResult: UNDERFLOW!\n");
        return;
    }
    int pos;
    printf("\nEnter position to delete (1 to %d): ", size);
    scanf("%d", &pos);
    if (pos < 1 || pos > size) {
        printf("Result: INVALID POSITION!\n");
    }
    else {
        printf("Deleted element: %d\n", a[pos - 1]);
        for (int i = pos - 1; i < size - 1; i++) a[i] = a[i + 1];
        size--;
    }
}
void sorting() {
    if (size < 2) return;
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (a[j] > a[j + 1]) {
                int temp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = temp;
            }
        }
    }
    printf("\nArray Sorted!\n");
}
void searching() {
    int num, found = 1;
    printf("\nEnter element to search: ");
    scanf("%d", &num);
    for (int i = 0; i < size; i++) {
        if (a[i] == num) {
            printf("Found at position %d.\n", i + 1);
            found = 0;
            break;
        }
    }
    if (found) printf("Not found.\n");
}
int main() {
    printf("Enter the Maximum Array Size: ");
    scanf("%d", &limit);
    printf("Enter %d elements separated by space: ", limit);
    for (int i = 0; i < limit; i++) {
        scanf("%d", &a[i]);
        size++;
    }
    int choice;
    while (1) {
        printf("\n--- ARRAY MENU ---");
        printf("\n1. Insert\n2. Delete\n3. Sort\n4. Search\n5. Display\n6. Exit\nChoice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1: insert();
            break;
            case 2: deletion();
            break;
            case 3: sorting();
            break;
            case 4: searching();
            break;
            case 5: display();
            break;
            case 6: printf("Exiting...");
            return 0;
            default: printf("Invalid choice!\n");
        }
    }
}
