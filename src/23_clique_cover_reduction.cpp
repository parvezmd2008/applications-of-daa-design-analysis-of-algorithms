/*
Clique-to-vertex-cover reduction builder
Input: n m k (n<=100, 0<=k<=n); m undirected edges. Produces a vertex-cover decision instance.
Method: Polynomial clique-to-vertex-cover reduction: O(V^2 + E) time, O(V^2) storage.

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

int connected[100][100];

int main(void)
{
    int numberOfVertices = readNumber(0, 100);
    int numberOfEdges = readNumber(0, 10000);
    int requiredCliqueSize = readNumber(0, numberOfVertices);
    for (int edge = 0; edge < numberOfEdges; edge++)
    {
        int first = readNumber(0, numberOfVertices - 1);
        int second = readNumber(0, numberOfVertices - 1);
        if (first == second)
        {
            fprintf(stderr, "Self-loops are not supported.\n");
            return 1;
        }
        connected[first][second] = connected[second][first] = 1;
    }

    /* The complement contains exactly the missing edges between different vertices. */
    int complementEdges = 0;
    for (int first = 0; first < numberOfVertices; first++)
    {
        for (int second = first + 1; second < numberOfVertices; second++)
        {
            if (!connected[first][second])
                complementEdges++;
        }
    }
    int coverBudget = numberOfVertices - requiredCliqueSize;
    printf("Vertex-cover instance: n=%d, m=%d, budget=%d\nComplement edges:\n", numberOfVertices,
           complementEdges, coverBudget);
    for (int first = 0; first < numberOfVertices; first++)
    {
        for (int second = first + 1; second < numberOfVertices; second++)
        {
            if (!connected[first][second])
                printf("%d %d\n", first, second);
        }
    }

    /* A clique in G is an independent set in complement(G).
       The vertices outside an independent set form a vertex cover. */
    printf("G has a clique of size >= %d iff its complement has a vertex cover of size <= %d.\n",
           requiredCliqueSize, coverBudget);
    return 0;
}
