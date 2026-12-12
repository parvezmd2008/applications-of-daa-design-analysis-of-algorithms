/*
All-pairs travel cost table
Input: n m (n<=100); m directed edges from to signed_cost.
Method: Floyd-Warshall DP: O(V^3) time, O(V^2) storage.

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
long long distanceTable[100][100];

int main(void)
{
    int numberOfVertices = readNumber(1, 100);
    int numberOfEdges = readNumber(0, 10000);
    for (int from = 0; from < numberOfVertices; from++)
    {
        for (int to = 0; to < numberOfVertices; to++)
        {
            if (from == to)
                distanceTable[from][to] = 0;
            else
                distanceTable[from][to] = INFINITY_COST;
        }
    }
    for (int edge = 0; edge < numberOfEdges; edge++)
    {
        int from = readNumber(0, numberOfVertices - 1);
        int to = readNumber(0, numberOfVertices - 1);
        int cost = readNumber(-1000000, 1000000);
        if (cost < distanceTable[from][to])
            distanceTable[from][to] = cost;
    }

    /* Try each vertex as an allowed intermediate stop. */
    for (int via = 0; via < numberOfVertices; via++)
    {
        for (int from = 0; from < numberOfVertices; from++)
        {
            for (int to = 0; to < numberOfVertices; to++)
            {
                if (distanceTable[from][via] != INFINITY_COST &&
                    distanceTable[via][to] != INFINITY_COST)
                {
                    long long candidate = distanceTable[from][via] + distanceTable[via][to];
                    /* Repeated negative cycles can amplify costs: safely cap the magnitude. */
                    if (candidate < -INFINITY_COST)
                        candidate = -INFINITY_COST;
                    if (candidate < distanceTable[from][to])
                        distanceTable[from][to] = candidate;
                }
            }
        }
    }

    for (int from = 0; from < numberOfVertices; from++)
    {
        for (int to = 0; to < numberOfVertices; to++)
        {
            int unbounded = 0;
            for (int cycle = 0; cycle < numberOfVertices; cycle++)
            {
                if (distanceTable[cycle][cycle] < 0 &&
                    distanceTable[from][cycle] != INFINITY_COST &&
                    distanceTable[cycle][to] != INFINITY_COST)
                    unbounded = 1;
            }
            if (to > 0)
                printf(" ");
            if (unbounded)
                printf("-INF");
            else if (distanceTable[from][to] == INFINITY_COST)
                printf("INF");
            else
                printf("%lld", distanceTable[from][to]);
        }
        printf("\n");
    }
    return 0;
}
