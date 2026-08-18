/*
5.2 Aim of the program: Huffman coding assigns variable length code words to fixed length input characters based on their
frequencies or probabilities of occurrence.
Given a set of characters along with their frequency of occurrences,
write a C program to construct a Huffman tree.

Note
● Declare a structure SYMBOL having members alphabet and frequency. Create a Min-Priority Queue, keyed on frequency attributes.
● Create an array of structures where size=number of alphabets.

Input:
    Enter the number of distinct alphabets: 6
    Enter the alphabets:      a     b       c       d       e       f
    Enter its frequencies:    45    13      12      16      9       5

Output:
In-order traversal of the tree (Huffman): a  c  b  f  e  d
*/

#include <stdio.h>
#include <stdlib.h>

typedef struct symb
{
    char c;
    int freq;
} SYMBOL;

typedef struct Node
{
    SYMBOL symbol;
    struct Node *left, *right;
} Node;

typedef struct MinHeap
{
    unsigned size;
    unsigned capacity;
    Node **array;
} MinHeap;

Node *createNode(SYMBOL symbol, Node *left, Node *right)
{
    Node *newNode = (Node *)malloc(sizeof(Node));
    if (newNode == NULL)
    {
        printf("Allocation failed\n");
        exit(1);
    }
    newNode->symbol = symbol;
    newNode->left = left;
    newNode->right = right;
    return newNode;
}

void swapNodes(Node **a, Node **b)
{
    Node *t = *a;
    *a = *b;
    *b = t;
}

void minHeapify(MinHeap *minHeap, int idx)
{
    int smallest = idx;
    int left = 2 * idx + 1;
    int right = 2 * idx + 2;

    if (left < minHeap->size && minHeap->array[left]->symbol.freq < minHeap->array[smallest]->symbol.freq)
        smallest = left;

    if (right < minHeap->size && minHeap->array[right]->symbol.freq < minHeap->array[smallest]->symbol.freq)
        smallest = right;

    if (smallest != idx)
    {
        swapNodes(&minHeap->array[smallest], &minHeap->array[idx]);
        minHeapify(minHeap, smallest);
    }
}

Node *extractMin(MinHeap *minHeap)
{
    Node *temp = minHeap->array[0];
    minHeap->array[0] = minHeap->array[minHeap->size - 1];
    --minHeap->size;
    minHeapify(minHeap, 0);
    return temp;
}

void insertMinHeap(MinHeap *minHeap, Node *node)
{
    ++minHeap->size;
    int i = minHeap->size - 1;
    while (i && node->symbol.freq < minHeap->array[(i - 1) / 2]->symbol.freq)
    {
        minHeap->array[i] = minHeap->array[(i - 1) / 2];
        i = (i - 1) / 2;
    }
    minHeap->array[i] = node;
}

void buildMinHeap(MinHeap *minHeap)
{
    int n = minHeap->size - 1;
    for (int i = (n - 1) / 2; i >= 0; --i)
        minHeapify(minHeap, i);
}

MinHeap *createMinHeap(unsigned capacity)
{
    MinHeap *minHeap = (MinHeap *)malloc(sizeof(MinHeap));
    minHeap->size = 0;
    minHeap->capacity = capacity;
    minHeap->array = (Node **)malloc(minHeap->capacity * sizeof(Node *));
    return minHeap;
}

Node *buildHuffmanTree(SYMBOL symbols[], int size)
{
    Node *left, *right, *top;
    MinHeap *minHeap = createMinHeap(size);

    for (int i = 0; i < size; ++i)
        minHeap->array[i] = createNode(symbols[i], NULL, NULL);

    minHeap->size = size;
    buildMinHeap(minHeap);

    while (minHeap->size != 1)
    {
        left = extractMin(minHeap);
        right = extractMin(minHeap);

        if (left->symbol.freq > right->symbol.freq)
        {
            Node *temp = left;
            left = right;
            right = temp;
        }

        SYMBOL internal_symbol = {'$', left->symbol.freq + right->symbol.freq};
        top = createNode(internal_symbol, left, right);
        insertMinHeap(minHeap, top);
    }
    Node *root = extractMin(minHeap);
    free(minHeap->array);
    free(minHeap);
    return root;
}

void printInOrder(Node *node)
{
    if (node == NULL)
    {
        return;
    }
    printInOrder(node->left);
    if (node->left == NULL && node->right == NULL)
        printf("%c ", node->symbol.c);
    printInOrder(node->right);
}

void freeTree(Node *node)
{
    if (node == NULL)
        return;
    freeTree(node->left);
    freeTree(node->right);
    free(node);
}

int main()
{
    int n;
    printf("Enter number of distinct alphabets: ");
    scanf("%d", &n);

    if (n <= 0)
    {
        printf("Number of alphabets must be positive.\n");
        return 1;
    }

    SYMBOL symbols[n];
    for (int i = 0; i < n; i++)
    {
        printf("Enter alphabet %d: ", i + 1);
        scanf(" %c", &symbols[i].c);
        printf("Enter frequency of %c: ", symbols[i].c);
        scanf("%d", &symbols[i].freq);
    }

    Node *root = buildHuffmanTree(symbols, n);

    printf("In-order traversal of the tree (Huffman): ");
    printInOrder(root);
    printf("\n");

    freeTree(root);

    return 0;
}

// OUTPUT:
/*

infinity@Silverstar:~$ gcc 5.2.c
infinity@Silverstar:~$ ./a.out
Enter number of distinct alphabets: 6
Enter alphabet 1: a
Enter frequency of a: 45
Enter alphabet 2: b
Enter frequency of b: 13
Enter alphabet 3: c
Enter frequency of c: 12
Enter alphabet 4: d
Enter frequency of d: 16
Enter alphabet 5: e
Enter frequency of e: 9
Enter alphabet 6: f
Enter frequency of f: 5
In-order traversal of the tree (Huffman): a c b f e d

*/