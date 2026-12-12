/*
Visit-every-site inspection loop
Input: n m (3<=n<=12); m undirected road edges u v.
Method: Hamiltonian-cycle backtracking: O(n!) search time, O(n^2) graph storage.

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

int numberOfSites;
int road[12][12], route[13], visited[12];

int extendRoute(int position)
{
    if (position == numberOfSites)
    {
        /* Every site is included, but a cycle must also return to depot 0. */
        return road[route[position - 1]][0];
    }
    for (int site = 1; site < numberOfSites; site++)
    {
        if (!visited[site] && road[route[position - 1]][site])
        {
            visited[site] = 1;
            route[position] = site;
            if (extendRoute(position + 1))
                return 1;
            visited[site] = 0;
        }
    }
    return 0;
}

int main(void)
{
    numberOfSites = readNumber(3, 12);
    int numberOfRoads = readNumber(0, 1000);
    for (int i = 0; i < numberOfRoads; i++)
    {
        int first = readNumber(0, numberOfSites - 1);
        int second = readNumber(0, numberOfSites - 1);
        if (first == second)
        {
            fprintf(stderr, "Self-loops are not supported.\n");
            return 1;
        }
        road[first][second] = road[second][first] = 1;
    }
    route[0] = 0;
    visited[0] = 1;
    if (!extendRoute(1))
    {
        printf("No Hamiltonian cycle exists.\n");
        return 0;
    }
    printf("Inspection cycle:");
    for (int i = 0; i < numberOfSites; i++)
        printf(" %d", route[i]);
    printf(" 0\n");
    return 0;
}
