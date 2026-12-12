/*
Text compression demonstrator
Input: One complete line, including spaces, up to 10000 bytes.
Method: Huffman coding with array scans: O(L + k^2 + B) time, where B is the encoded output length.

This is a standalone, beginner-style C++ program.
It deliberately uses C-style input/output, arrays, and ordinary functions.
*/

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Read one integer and check its allowed range. */
int readNumber(int minimum, int maximum)
{
    int number;
    if (scanf("%d", &number) != 1 || number < minimum || number > maximum)
    {
        fprintf(stderr, "Invalid input. Expected an integer from %d to %d.\n", minimum, maximum);
        exit(1);
    }
    return number;
}

struct Node
{
    int frequency;
    int character;
    int left;
    int right;
    int alreadyUsed;
};
Node tree[512];
int numberOfNodes = 0;
char codes[256][257];

/* Find the smallest unused root. A plain scan replaces a priority queue. */
int findSmallestRoot(void)
{
    int smallest = -1;
    for (int i = 0; i < numberOfNodes; i++)
    {
        if (!tree[i].alreadyUsed)
        {
            if (smallest == -1 || tree[i].frequency < tree[smallest].frequency)
                smallest = i;
        }
    }
    return smallest;
}

/* Left edges add 0; right edges add 1. Leaves hold characters. */
void makeCodes(int node, char path[], int length)
{
    if (tree[node].character != -1)
    {
        if (length == 0)
        {
            path[0] = '0';
            length = 1;
        }
        path[length] = '\0';
        strcpy(codes[tree[node].character], path);
        return;
    }
    path[length] = '0';
    makeCodes(tree[node].left, path, length + 1);
    path[length] = '1';
    makeCodes(tree[node].right, path, length + 1);
}

int main(void)
{
    char text[10002];
    if (fgets(text, sizeof(text), stdin) == NULL)
    {
        fprintf(stderr, "Expected text.\n");
        return 1;
    }
    int length = (int)strlen(text);
    if (length > 0 && text[length - 1] == '\n')
        text[--length] = '\0';
    if (length > 0 && text[length - 1] == '\r')
        text[--length] = '\0';
    if (length > 10000)
    {
        fprintf(stderr, "Text too long.\n");
        return 1;
    }
    if (length == 0)
    {
        printf("Empty text: 0 encoded bits.\n");
        return 0;
    }

    int frequencies[256] = {0};
    for (int i = 0; i < length; i++)
        frequencies[(unsigned char)text[i]]++;

    int remainingRoots = 0;
    for (int c = 0; c < 256; c++)
    {
        if (frequencies[c] > 0)
        {
            tree[numberOfNodes].frequency = frequencies[c];
            tree[numberOfNodes].character = c;
            tree[numberOfNodes].left = -1;
            tree[numberOfNodes].right = -1;
            numberOfNodes++;
            remainingRoots++;
        }
    }

    /* Repeatedly join the two least-frequent trees. */
    while (remainingRoots > 1)
    {
        int first = findSmallestRoot();
        tree[first].alreadyUsed = 1;
        int second = findSmallestRoot();
        tree[second].alreadyUsed = 1;
        tree[numberOfNodes].frequency = tree[first].frequency + tree[second].frequency;
        tree[numberOfNodes].character = -1;
        tree[numberOfNodes].left = first;
        tree[numberOfNodes].right = second;
        numberOfNodes++;
        remainingRoots--;
    }

    int root = findSmallestRoot();
    char path[257];
    makeCodes(root, path, 0);
    for (int c = 0; c < 256; c++)
        if (frequencies[c])
            printf("Byte %d: %s\n", c, codes[c]);

    int encodedLength = 0;
    printf("Encoded: ");
    for (int i = 0; i < length; i++)
    {
        printf("%s", codes[(unsigned char)text[i]]);
        encodedLength += (int)strlen(codes[(unsigned char)text[i]]);
    }

    /* Decode by walking the actual tree, so the round trip is demonstrated. */
    printf("\nDecoded: ");
    int current = root;
    for (int i = 0; i < length; i++)
    {
        char *bits = codes[(unsigned char)text[i]];
        for (int j = 0; bits[j] != '\0'; j++)
        {
            if (tree[root].character != -1)
            {
                putchar(tree[root].character);
                continue;
            }
            if (bits[j] == '0')
                current = tree[current].left;
            else
                current = tree[current].right;
            if (tree[current].character != -1)
            {
                putchar(tree[current].character);
                current = root;
            }
        }
    }
    printf("\nOriginal bits: %d\nPayload bits: %d\n", length * 8, encodedLength);
    return 0;
}
