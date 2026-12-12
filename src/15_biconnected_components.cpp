/*
Network single-point failure analyzer
Input: n m (n<=100, m<=1000); m undirected edges u v. Parallel edges allowed.
Method: Tarjan DFS low-link method with an edge stack; simple edge-list scans take O(VE + V) time.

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
int discovery[100], low[100], articulation[100];
int edgeStack[1000], stackSize = 0;
int bridgeStart[1000], bridgeEnd[1000], bridgeCount = 0;
int clockValue = 0, blockCount = 0;

/* discovery[u]: when DFS first visited u.
   low[u]: the earliest discovery reachable below u, using a back edge.
   parentEdge identifies an edge, not just a parent vertex, so parallel edges work. */
void findBlocks(int vertex, int parentEdge)
{
    clockValue++;
    discovery[vertex] = low[vertex] = clockValue;
    int children = 0;

    for (int edge = 0; edge < numberOfEdges; edge++)
    {
        int neighbor;
        if (edgeStart[edge] == vertex)
            neighbor = edgeEnd[edge];
        else if (edgeEnd[edge] == vertex)
            neighbor = edgeStart[edge];
        else
            continue;
        if (edge == parentEdge)
            continue;

        if (discovery[neighbor] == 0)
        {
            children++;
            edgeStack[stackSize++] = edge;
            findBlocks(neighbor, edge);
            if (low[neighbor] < low[vertex])
                low[vertex] = low[neighbor];

            if (low[neighbor] > discovery[vertex])
            {
                bridgeStart[bridgeCount] = vertex;
                bridgeEnd[bridgeCount++] = neighbor;
            }

            if (low[neighbor] >= discovery[vertex])
            {
                if (parentEdge != -1 || children > 1)
                    articulation[vertex] = 1;
                printf("Block %d:", ++blockCount);
                int poppedEdge;
                do
                {
                    poppedEdge = edgeStack[--stackSize];
                    printf(" (%d,%d)", edgeStart[poppedEdge], edgeEnd[poppedEdge]);
                } while (poppedEdge != edge);
                printf("\n");
            }
        }
        else if (discovery[neighbor] < discovery[vertex])
        {
            /* This edge leads back to an ancestor. */
            edgeStack[stackSize++] = edge;
            if (discovery[neighbor] < low[vertex])
                low[vertex] = discovery[neighbor];
        }
    }
}

int main(void)
{
    numberOfVertices = readNumber(1, 100);
    numberOfEdges = readNumber(0, 1000);
    int degree[100] = {0};
    for (int edge = 0; edge < numberOfEdges; edge++)
    {
        edgeStart[edge] = readNumber(0, numberOfVertices - 1);
        edgeEnd[edge] = readNumber(0, numberOfVertices - 1);
        if (edgeStart[edge] == edgeEnd[edge])
        {
            fprintf(stderr, "Self-loops are not supported.\n");
            return 1;
        }
        degree[edgeStart[edge]]++;
        degree[edgeEnd[edge]]++;
    }
    for (int vertex = 0; vertex < numberOfVertices; vertex++)
    {
        if (!discovery[vertex])
        {
            if (degree[vertex] == 0)
                printf("Block %d: isolated vertex %d\n", ++blockCount, vertex);
            findBlocks(vertex, -1);
        }
    }
    printf("Articulation vertices:");
    for (int vertex = 0; vertex < numberOfVertices; vertex++)
        if (articulation[vertex])
            printf(" %d", vertex);
    printf("\nBridges:");
    for (int i = 0; i < bridgeCount; i++)
        printf(" (%d,%d)", bridgeStart[i], bridgeEnd[i]);
    printf("\n");
    return 0;
}
