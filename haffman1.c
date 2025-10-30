#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_SYMBOLS 100  
typedef struct Node {
    char symbol;
    int freq;
    struct Node *left, *right;
} Node;
typedef struct MinHeap {
    int size;
    Node* array[2 * MAX_SYMBOLS - 1];   
} MinHeap;
Node* createNode(char symbol, int freq) {
    Node* node = (Node*) malloc(sizeof(Node));
    node->symbol = symbol;
    node->freq = freq;
    node->left = node->right = NULL;
    return node;
}
MinHeap* createMinHeap() {
    MinHeap* heap = (MinHeap*) malloc(sizeof(MinHeap));
    heap->size = 0;
    return heap;
}
int compareNodes(Node* a, Node* b) {
    return (a->freq - b->freq);
}
void swapNode(Node** a, Node** b) {
    Node* temp = *a;
    *a = *b;
    *b = temp;
}
void minHeapify(MinHeap* heap, int idx) {
    int smallest = idx;
    int left = 2 * idx + 1;
    int right = 2 * idx + 2;

    if (left < heap->size && compareNodes(heap->array[left], heap->array[smallest]) < 0)
        smallest = left;
    if (right < heap->size && compareNodes(heap->array[right], heap->array[smallest]) < 0)
        smallest = right;

    if (smallest != idx) {
        swapNode(&heap->array[smallest], &heap->array[idx]);
        minHeapify(heap, smallest);
    }
}
void insertMinHeap(MinHeap* heap, Node* node) {
    int i = heap->size++;
    heap->array[i] = node;

    while (i && compareNodes(heap->array[i], heap->array[(i - 1) / 2]) < 0) {
        swapNode(&heap->array[i], &heap->array[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
}
Node* extractMin(MinHeap* heap) {
    Node* temp = heap->array[0];
    heap->array[0] = heap->array[--heap->size];
    minHeapify(heap, 0);
    return temp;
}
Node* buildHuffmanTree(char symbols[], int freq[], int n) {
    MinHeap* heap = createMinHeap();
    for (int i = 0; i < n; i++) {
        insertMinHeap(heap, createNode(symbols[i], freq[i]));
    }
    while (heap->size > 1) {
        Node* left = extractMin(heap);
        Node* right = extractMin(heap);
        Node* top = createNode('\0', left->freq + right->freq);
        top->left = left;
        top->right = right;
        insertMinHeap(heap, top);
    }
    Node* root = extractMin(heap);
    free(heap);
    return root;
}
void generateCodes(Node* root, int arr[], int top, char codes[][MAX_SYMBOLS], char symbols[], int n) {
    if (root->left) {
        arr[top] = 0;
        generateCodes(root->left, arr, top + 1, codes, symbols, n);
    }
    if (root->right) {
        arr[top] = 1;
        generateCodes(root->right, arr, top + 1, codes, symbols, n);
    }
    if (!root->left && !root->right) {
        for (int i = 0; i < n; i++) {
            if (symbols[i] == root->symbol) {
                for (int j = 0; j < top; j++) {
                    codes[i][j] = arr[j] + '0';
                }
                codes[i][top] = '\0';
            }
        }
    }
}
int calculateTotalBits(char codes[][MAX_SYMBOLS], int freq[], int n) {
    int total = 0;
    for (int i = 0; i < n; i++) {
        total += freq[i] * strlen(codes[i]);
    }
    return total;
}
int main() {
    int n;
    char symbols[MAX_SYMBOLS];
    int freq[MAX_SYMBOLS];
    printf("Enter number of symbols: ");
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        printf("Enter symbol %d: ", i + 1);
        scanf(" %c", &symbols[i]);
        printf("Enter frequency for '%c': ", symbols[i]);
        scanf("%d", &freq[i]);
    }
    Node* root = buildHuffmanTree(symbols, freq, n);
    char codes[MAX_SYMBOLS][MAX_SYMBOLS];  
    for (int i = 0; i < n; i++)
        codes[i][0] = '\0';
    int arr[MAX_SYMBOLS], top = 0;
    generateCodes(root, arr, top, codes, symbols, n);
    printf("\nHuffman Codes:\n");
    printf("Letter   Frequency   Code\n");
    for (int i = 0; i < n; i++) {
        printf("  %c         %d       %s\n", symbols[i], freq[i], codes[i]);
    }
    int totalBits = calculateTotalBits(codes, freq, n);
    printf("\nTotal bits required: %d\n", totalBits);
    printf("Total bytes required: %.2f\n", totalBits / 8.0);
    return 0;
}
