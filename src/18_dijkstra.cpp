/*
Nonnegative-cost route finder
Input: n m source (n<=100); m directed edges from to nonnegative_cost.
Method: Dijkstra with array-based minimum selection and an adjacency matrix: O(V^2 + E) time and
O(V^2) space.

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
long long roadCost[100][100], shortest[100];
int finished[100], parent[100];

int main(void)
{
    int numberOfVertices = readNumber(1, 100);
    int numberOfEdges = readNumber(0, 10000);
    int source = readNumber(0, numberOfVertices - 1);
    for (int i = 0; i < numberOfVertices; i++)
    {
        shortest[i] = INFINITY_COST;
        parent[i] = -1;
        for (int j = 0; j < numberOfVertices; j++)
            roadCost[i][j] = INFINITY_COST;
    }
    for (int i = 0; i < numberOfEdges; i++)
    {
        int from = readNumber(0, numberOfVertices - 1);
        int to = readNumber(0, numberOfVertices - 1);
        int cost = readNumber(0, 1000000);
        if (cost < roadCost[from][to])
            roadCost[from][to] = cost;
    }
    shortest[source] = 0;

    for (int step = 0; step < numberOfVertices; step++)
    {
        /* Find the unfinished vertex with the smallest current distance. */
        int current = -1;
        for (int vertex = 0; vertex < numberOfVertices; vertex++)
        {
            if (!finished[vertex] && (current == -1 || shortest[vertex] < shortest[current]))
                current = vertex;
        }
        if (current == -1 || shortest[current] == INFINITY_COST)
            break;
        finished[current] = 1;

        /* Relax all outgoing edges from this vertex. */
        for (int next = 0; next < numberOfVertices; next++)
        {
            if (!finished[next] && roadCost[current][next] < INFINITY_COST)
            {
                long long candidate = shortest[current] + roadCost[current][next];
                if (candidate < shortest[next])
                {
                    shortest[next] = candidate;
                    parent[next] = current;
                }
            }
        }
    }

    for (int vertex = 0; vertex < numberOfVertices; vertex++)
    {
        printf("%d: ", vertex);
        if (shortest[vertex] == INFINITY_COST)
        {
            printf("unreachable\n");
            continue;
        }
        printf("%lld; route", shortest[vertex]);
        int reversedRoute[100], length = 0, current = vertex;
        while (current != -1)
        {
            reversedRoute[length++] = current;
            current = parent[current];
        }
        for (int i = length - 1; i >= 0; i--)
            printf(" %d", reversedRoute[i]);
        printf("\n");
    }
    return 0;
}
