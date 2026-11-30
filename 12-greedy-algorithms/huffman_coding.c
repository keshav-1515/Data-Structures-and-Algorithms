/*
 * Huffman coding using a frequency table and a binary min-heap.
 * Source: New AI-assisted practice implementation (2026).
 * Complexity: O(n + k log k) time and O(k) auxiliary space, where k is the
 * number of distinct byte values.
 */
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ALPHABET_SIZE 256
#define MAX_TEXT_LENGTH 1024

typedef struct HuffmanNode {
    unsigned char character;
    int frequency;
    struct HuffmanNode *left;
    struct HuffmanNode *right;
} HuffmanNode;

typedef struct {
    HuffmanNode *items[ALPHABET_SIZE];
    int size;
} MinHeap;

static HuffmanNode *createNode(unsigned char character, int frequency,
                               HuffmanNode *left, HuffmanNode *right) {
    HuffmanNode *node = malloc(sizeof(*node));
    if (node != NULL) {
        node->character = character;
        node->frequency = frequency;
        node->left = left;
        node->right = right;
    }
    return node;
}

static void swapNodes(HuffmanNode **first, HuffmanNode **second) {
    HuffmanNode *temporary = *first;
    *first = *second;
    *second = temporary;
}

static int insertHeap(MinHeap *heap, HuffmanNode *node) {
    int index;

    if (heap->size == ALPHABET_SIZE) {
        return 0;
    }
    index = heap->size++;
    heap->items[index] = node;

    while (index > 0) {
        int parent = (index - 1) / 2;
        if (heap->items[parent]->frequency <= heap->items[index]->frequency) {
            break;
        }
        swapNodes(&heap->items[parent], &heap->items[index]);
        index = parent;
    }
    return 1;
}

static HuffmanNode *removeMinimum(MinHeap *heap) {
    HuffmanNode *minimum;
    int index = 0;

    if (heap->size == 0) {
        return NULL;
    }
    minimum = heap->items[0];
    heap->size--;
    if (heap->size == 0) {
        return minimum;
    }
    heap->items[0] = heap->items[heap->size];

    while (1) {
        int left = 2 * index + 1;
        int right = 2 * index + 2;
        int smallest = index;

        if (left < heap->size &&
            heap->items[left]->frequency < heap->items[smallest]->frequency) {
            smallest = left;
        }
        if (right < heap->size &&
            heap->items[right]->frequency < heap->items[smallest]->frequency) {
            smallest = right;
        }
        if (smallest == index) {
            break;
        }
        swapNodes(&heap->items[index], &heap->items[smallest]);
        index = smallest;
    }
    return minimum;
}

static void freeTree(HuffmanNode *root) {
    if (root != NULL) {
        freeTree(root->left);
        freeTree(root->right);
        free(root);
    }
}

static HuffmanNode *buildHuffmanTree(const int frequency[], int *valid) {
    MinHeap heap = {{NULL}, 0};

    for (int character = 0; character < ALPHABET_SIZE; character++) {
        if (frequency[character] > 0) {
            HuffmanNode *node = createNode((unsigned char)character,
                                           frequency[character], NULL, NULL);
            if (node == NULL || !insertHeap(&heap, node)) {
                free(node);
                while (heap.size > 0) {
                    freeTree(removeMinimum(&heap));
                }
                *valid = 0;
                return NULL;
            }
        }
    }

    while (heap.size > 1) {
        HuffmanNode *left = removeMinimum(&heap);
        HuffmanNode *right = removeMinimum(&heap);
        HuffmanNode *parent = createNode(0, left->frequency + right->frequency,
                                         left, right);
        if (parent == NULL || !insertHeap(&heap, parent)) {
            if (parent == NULL) {
                freeTree(left);
                freeTree(right);
            } else {
                freeTree(parent);
            }
            while (heap.size > 0) {
                freeTree(removeMinimum(&heap));
            }
            *valid = 0;
            return NULL;
        }
    }

    *valid = 1;
    return removeMinimum(&heap);
}

static void displayCharacter(unsigned char character) {
    if (character == ' ') {
        printf("[space]");
    } else if (character == '\t') {
        printf("[tab]");
    } else if (isprint(character)) {
        printf("%c", character);
    } else {
        printf("0x%02X", character);
    }
}

static void displayCodes(const HuffmanNode *root, char code[], int depth) {
    if (root->left == NULL && root->right == NULL) {
        displayCharacter(root->character);
        printf(": ");
        if (depth == 0) {
            printf("0");
        } else {
            code[depth] = '\0';
            printf("%s", code);
        }
        printf(" (frequency %d)\n", root->frequency);
        return;
    }

    if (root->left != NULL) {
        code[depth] = '0';
        displayCodes(root->left, code, depth + 1);
    }
    if (root->right != NULL) {
        code[depth] = '1';
        displayCodes(root->right, code, depth + 1);
    }
}

int main(void) {
    char text[MAX_TEXT_LENGTH];
    int frequency[ALPHABET_SIZE] = {0};
    HuffmanNode *root;
    char code[ALPHABET_SIZE];
    int valid;

    printf("Enter text to encode: ");
    if (fgets(text, sizeof(text), stdin) == NULL) {
        printf("Unable to read text.\n");
        return 1;
    }
    if (strchr(text, '\n') == NULL && !feof(stdin)) {
        printf("Text is too long.\n");
        return 1;
    }
    text[strcspn(text, "\n")] = '\0';
    if (text[0] == '\0') {
        printf("Text must not be empty.\n");
        return 1;
    }

    for (size_t index = 0; text[index] != '\0'; index++) {
        frequency[(unsigned char)text[index]]++;
    }

    root = buildHuffmanTree(frequency, &valid);
    if (!valid || root == NULL) {
        printf("Unable to build the Huffman tree.\n");
        return 1;
    }

    printf("Huffman codes:\n");
    displayCodes(root, code, 0);
    freeTree(root);
    return 0;
}
