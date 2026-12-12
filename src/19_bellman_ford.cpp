/*
Route costs with credits and negative edges
Input: n m source (n<=100, m<=1000); m directed edges from to signed_cost.
Method: Bellman-Ford with array-based negative-cycle propagation: O(VE + V) time, O(V+E) storage.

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

const long long INFINITY_COST = 1000000000000000LL;
int edgeStart[1000], edgeEnd[1000], edgeCost[1000];
long long shortest[100];
int affectedByNegativeCycle[100];

int main(void)
{
    int numberOfVertices = readNumber(1, 100);
    int numberOfEdges = readNumber(0, 1000);
    int source = readNumber(0, numberOfVertices - 1);
    for (int i = 0; i < numberOfEdges; i++)
    {
        edgeStart[i] = readNumber(0, numberOfVertices - 1);
        edgeEnd[i] = readNumber(0, numberOfVertices - 1);
        edgeCost[i] = readNumber(-1000000, 1000000);
    }
    for (int vertex = 0; vertex < numberOfVertices; vertex++)
        shortest[vertex] = INFINITY_COST;
    shortest[source] = 0;

    /* A shortest simple path has at most V-1 edges. Relax all edges V-1 times. */
    for (int pass = 1; pass < numberOfVertices; pass++)
    {
        int changed = 0;
        for (int edge = 0; edge < numberOfEdges; edge++)
        {
            int from = edgeStart[edge], to = edgeEnd[edge];
            if (shortest[from] != INFINITY_COST)
            {
                long long candidate = shortest[from] + edgeCost[edge];
                if (candidate < shortest[to])
                {
                    shortest[to] = candidate;
                    changed = 1;
                }
            }
        }
        if (!changed)
            break;
    }

    /* Any further improvement is evidence of a source-reachable negative cycle. */
    for (int edge = 0; edge < numberOfEdges; edge++)
    {
        int from = edgeStart[edge], to = edgeEnd[edge];
        if (shortest[from] != INFINITY_COST && shortest[from] + edgeCost[edge] < shortest[to])
        {
            affectedByNegativeCycle[to] = 1;
        }
    }
    /* Mark every vertex reachable downstream of such a cycle. */
    for (int pass = 0; pass < numberOfVertices; pass++)
    {
        for (int edge = 0; edge < numberOfEdges; edge++)
        {
            if (affectedByNegativeCycle[edgeStart[edge]])
                affectedByNegativeCycle[edgeEnd[edge]] = 1;
        }
    }
    for (int vertex = 0; vertex < numberOfVertices; vertex++)
    {
        printf("%d: ", vertex);
        if (affectedByNegativeCycle[vertex])
            printf("-INF (reachable negative cycle)\n");
        else if (shortest[vertex] == INFINITY_COST)
            printf("unreachable\n");
        else
            printf("%lld\n", shortest[vertex]);
    }
    return 0;
}
