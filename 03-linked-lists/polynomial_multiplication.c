/*
 * Polynomial multiplication using linked lists sorted by descending exponent.
 * Source: New AI-assisted practice implementation (2026).
 * Complexity: Input building O(m² + n²); multiplication O(m * n * p) worst case
 * with sorted insertion into p result terms.
 * Space complexity: O(m + n + p) for input and result lists.
 * Assumption: At most 100 terms, coefficient magnitude at most 1000000, and
 * exponent at most 1000000 per input polynomial.
 */
#include <stdio.h>
#include <stdlib.h>

#define MAX_TERMS 100
#define MAX_COEFFICIENT 1000000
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

static void freePolynomial(Term *polynomial) {
    while (polynomial != NULL) {
        Term *nextTerm = polynomial->next;
        free(polynomial);
        polynomial = nextTerm;
    }
}

static Term *readPolynomial(const char *name, int *valid) {
    Term *polynomial = NULL;
    int termCount;

    printf("Enter number of terms in %s: ", name);
    if (scanf("%d", &termCount) != 1 || termCount < 0 || termCount > MAX_TERMS) {
        *valid = 0;
        return NULL;
    }

    printf("Enter coefficient and nonnegative exponent for each term:\n");
    for (int index = 0; index < termCount; index++) {
        int coefficient;
        int exponent;
        if (scanf("%d %d", &coefficient, &exponent) != 2 ||
            coefficient < -MAX_COEFFICIENT || coefficient > MAX_COEFFICIENT ||
            exponent < 0 || exponent > MAX_EXPONENT ||
            !insertTerm(&polynomial, coefficient, exponent)) {
            freePolynomial(polynomial);
            *valid = 0;
            return NULL;
        }
    }
    *valid = 1;
    return polynomial;
}

static Term *multiplyPolynomials(const Term *first, const Term *second, int *valid) {
    Term *result = NULL;

    for (const Term *left = first; left != NULL; left = left->next) {
        for (const Term *right = second; right != NULL; right = right->next) {
            if (!insertTerm(&result,
                            left->coefficient * right->coefficient,
                            left->exponent + right->exponent)) {
                freePolynomial(result);
                *valid = 0;
                return NULL;
            }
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

int main(void) {
    int valid;
    Term *first = readPolynomial("first polynomial", &valid);
    Term *second;
    Term *product;

    if (!valid) {
        printf("Invalid polynomial or memory allocation failed.\n");
        return 1;
    }
    second = readPolynomial("second polynomial", &valid);
    if (!valid) {
        printf("Invalid polynomial or memory allocation failed.\n");
        freePolynomial(first);
        return 1;
    }

    product = multiplyPolynomials(first, second, &valid);
    if (!valid) {
        printf("Memory allocation failed.\n");
        freePolynomial(first);
        freePolynomial(second);
        return 1;
    }

    printf("Product: ");
    displayPolynomial(product);

    freePolynomial(first);
    freePolynomial(second);
    freePolynomial(product);
    return 0;
}
