/*
Minimum link-monitoring station placement
Input: n m (n<=25); m undirected network edges u v.
Method: Exact uncovered-edge branching: O((V+E) 2^V) conservative time bound, O(V+E) storage.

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

int numberOfVertices, numberOfEdges;
int edgeStart[1000], edgeEnd[1000];
int selected[25], bestSelection[25];
int bestCount;

void findCover(int selectedCount)
{
    if (selectedCount >= bestCount)
        return;

    int uncoveredEdge = -1;
    for (int edge = 0; edge < numberOfEdges; edge++)
    {
        if (!selected[edgeStart[edge]] && !selected[edgeEnd[edge]])
        {
            uncoveredEdge = edge;
            break;
        }
    }
    if (uncoveredEdge == -1)
    {
        bestCount = selectedCount;
        for (int vertex = 0; vertex < numberOfVertices; vertex++)
            bestSelection[vertex] = selected[vertex];
        return;
    }

    /* At least one endpoint of an uncovered edge MUST be in any cover. */
    int first = edgeStart[uncoveredEdge], second = edgeEnd[uncoveredEdge];
    selected[first] = 1;
    findCover(selectedCount + 1);
    selected[first] = 0;

    selected[second] = 1;
    findCover(selectedCount + 1);
    selected[second] = 0;
}

int main(void)
{
    numberOfVertices = readNumber(0, 25);
    numberOfEdges = readNumber(0, 1000);
    for (int edge = 0; edge < numberOfEdges; edge++)
    {
        edgeStart[edge] = readNumber(0, numberOfVertices - 1);
        edgeEnd[edge] = readNumber(0, numberOfVertices - 1);
        if (edgeStart[edge] == edgeEnd[edge])
        {
            fprintf(stderr, "Self-loops are not supported.\n");
            return 1;
        }
    }

    /* Every vertex is always a valid initial cover. */
    bestCount = numberOfVertices;
    for (int vertex = 0; vertex < numberOfVertices; vertex++)
        bestSelection[vertex] = 1;
    findCover(0);

    printf("Minimum stations: %d\nPlace stations at:", bestCount);
    for (int vertex = 0; vertex < numberOfVertices; vertex++)
        if (bestSelection[vertex])
            printf(" %d", vertex);
    printf("\n");
    return 0;
}
