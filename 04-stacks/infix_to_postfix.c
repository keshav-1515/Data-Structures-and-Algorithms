/*
 * Stack-based infix to postfix conversion.
 * Source: DSA ACCESSMENT 1.docx (extracted from supplied material).
 * Complexity: O(n) time and O(n) stack/output space (valid bounded input).
 * Original algorithm retained; documentation added.
 */
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <math.h>
#define MAX 100
char stack[MAX];
int top = -1;
void push(char item) {
    if (top >= MAX - 1) return;
    stack[++top] = item;
}
char pop() {
    if (top == -1) return -1;
    return stack[top--];
}
int precedence(char symbol) {
    if (symbol == '^') return 3;
    if (symbol == '*' || symbol == '/') return 2;
    if (symbol == '+' || symbol == '-') return 1;
    return 0;
}
void infixToPostfix(char infix[], char postfix[]) {
    int i, j = 0;
    char item, x;
    push('(');
    strcat(infix, ")");
    for (i = 0; infix[i] != '\0'; i++) {
        item = infix[i];
        if (item == '(') {
            push(item);
        }
        else if (isdigit(item) || isalpha(item)) {
            postfix[j++] = item;
        }
        else if (item == ')') {
            while ((x = pop()) != '(') {
                postfix[j++] = x;
            }
        }
        else {
            while (precedence(stack[top]) >= precedence(item)) {
                postfix[j++] = pop();
            }
            push(item);
        }
    }
    postfix[j] = '\0';
}
int main() {
    char infix[MAX], postfix[MAX];
    printf("Enter Infix expression : ");
    scanf("%s", infix);
    infixToPostfix(infix, postfix);
    printf("Postfix Expression: %s\n", postfix);
    return 0;
}
