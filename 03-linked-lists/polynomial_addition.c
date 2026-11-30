/*
 * Polynomial addition using linked lists sorted by descending exponent.
 * Source: New AI-assisted practice implementation (2026).
 * Complexity: Building unsorted inputs is O(m² + n²); addition is O(m + n).
 * Space complexity: O(m + n) for the input and result lists.
 */
#include <stdio.h>
#include <stdlib.h>

#define MAX_EXPONENT 1000000

typedef struct Term {
    long long coefficient;
    int exponent;
    struct Term *next;
} Term;

static int insertTerm(Term **head, long long coefficient, int exponent) {
    Term *current = *head;
    Term *previous = NULL;
    Term *newTerm;

    if (coefficient == 0) {
        return 1;
    }
    while (current != NULL && current->exponent > exponent) {
        previous = current;
        current = current->next;
    }

    if (current != NULL && current->exponent == exponent) {
        current->coefficient += coefficient;
        if (current->coefficient == 0) {
            if (previous == NULL) {
                *head = current->next;
            } else {
                previous->next = current->next;
            }
            free(current);
        }
        return 1;
    }

    newTerm = malloc(sizeof(*newTerm));
    if (newTerm == NULL) {
        return 0;
    }
    newTerm->coefficient = coefficient;
    newTerm->exponent = exponent;
    newTerm->next = current;
    if (previous == NULL) {
        *head = newTerm;
    } else {
        previous->next = newTerm;
    }
    return 1;
}

static Term *readPolynomial(const char *name, int *valid) {
    Term *polynomial = NULL;
    int termCount;

    printf("Enter number of terms in %s: ", name);
    if (scanf("%d", &termCount) != 1 || termCount < 0 || termCount > 1000) {
        printf("Invalid term count.\n");
        *valid = 0;
        return NULL;
    }

    printf("Enter coefficient and nonnegative exponent for each term:\n");
    for (int index = 0; index < termCount; index++) {
        int coefficient;
        int exponent;
        if (scanf("%d %d", &coefficient, &exponent) != 2 ||
            exponent < 0 || exponent > MAX_EXPONENT ||
            !insertTerm(&polynomial, coefficient, exponent)) {
            printf("Invalid term or memory allocation failed.\n");
            while (polynomial != NULL) {
                Term *nextTerm = polynomial->next;
                free(polynomial);
                polynomial = nextTerm;
            }
            *valid = 0;
            return NULL;
        }
    }
    *valid = 1;
    return polynomial;
}

static void freePolynomial(Term *polynomial);

static Term *addPolynomials(const Term *first, const Term *second, int *valid) {
    Term *result = NULL;
    Term *tail = NULL;

    while (first != NULL || second != NULL) {
        long long coefficient;
        int exponent;

        if (second == NULL || (first != NULL && first->exponent > second->exponent)) {
            coefficient = first->coefficient;
            exponent = first->exponent;
            first = first->next;
        } else if (first == NULL || second->exponent > first->exponent) {
            coefficient = second->coefficient;
            exponent = second->exponent;
            second = second->next;
        } else {
            coefficient = first->coefficient + second->coefficient;
            exponent = first->exponent;
            first = first->next;
            second = second->next;
        }

        if (coefficient != 0) {
            Term *newTerm = malloc(sizeof(*newTerm));
            if (newTerm == NULL) {
                freePolynomial(result);
                *valid = 0;
                return NULL;
            }
            newTerm->coefficient = coefficient;
            newTerm->exponent = exponent;
            newTerm->next = NULL;
            if (result == NULL) {
                result = newTerm;
            } else {
                tail->next = newTerm;
            }
            tail = newTerm;
        }
    }
    *valid = 1;
    return result;
}

static void displayPolynomial(const Term *polynomial) {
    int firstTerm = 1;

    if (polynomial == NULL) {
        printf("0\n");
        return;
    }
    while (polynomial != NULL) {
        long long coefficient = polynomial->coefficient;
        if (!firstTerm) {
            printf(coefficient >= 0 ? " + " : " - ");
        } else if (coefficient < 0) {
            printf("-");
        }

        if (coefficient < 0) {
            coefficient = -coefficient;
        }
        printf("%lld", coefficient);
        if (polynomial->exponent > 0) {
            printf("x");
            if (polynomial->exponent > 1) {
                printf("^%d", polynomial->exponent);
            }
        }
        firstTerm = 0;
        polynomial = polynomial->next;
    }
    printf("\n");
}

static void freePolynomial(Term *polynomial) {
    while (polynomial != NULL) {
        Term *nextTerm = polynomial->next;
        free(polynomial);
        polynomial = nextTerm;
    }
}

int main(void) {
    int valid;
    Term *first = readPolynomial("first polynomial", &valid);
    Term *second;
    Term *sum;

    if (!valid) {
        return 1;
    }
    second = readPolynomial("second polynomial", &valid);
    if (!valid) {
        freePolynomial(first);
        return 1;
    }

    sum = addPolynomials(first, second, &valid);
    if (!valid) {
        printf("Memory allocation failed.\n");
        freePolynomial(first);
        freePolynomial(second);
        return 1;
    }

    printf("First polynomial: ");
    displayPolynomial(first);
    printf("Second polynomial: ");
    displayPolynomial(second);
    printf("Sum: ");
    displayPolynomial(sum);

    freePolynomial(first);
    freePolynomial(second);
    freePolynomial(sum);
    return 0;
}
