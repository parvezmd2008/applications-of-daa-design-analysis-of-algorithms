/*
Network reachability explorer
Input: n m start (n<=100); m undirected edges u v.
Method: Recursive DFS using an adjacency matrix: O(V^2 + E) time and O(V^2) storage.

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

int numberOfVertices;
int connected[100][100], visited[100];

/* Visit this vertex, then explore each unvisited neighbor completely. */
void depthFirstSearch(int vertex)
{
    visited[vertex] = 1;
    printf(" %d", vertex);
    for (int neighbor = 0; neighbor < numberOfVertices; neighbor++)
    {
        if (connected[vertex][neighbor] && !visited[neighbor])
            depthFirstSearch(neighbor);
    }
}

int main(void)
{
    numberOfVertices = readNumber(1, 100);
    int numberOfEdges = readNumber(0, 10000);
    int start = readNumber(0, numberOfVertices - 1);
    for (int i = 0; i < numberOfEdges; i++)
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
    printf("Reachable DFS order:");
    depthFirstSearch(start);
    printf("\nUnreachable:");
    for (int vertex = 0; vertex < numberOfVertices; vertex++)
        if (!visited[vertex])
            printf(" %d", vertex);
    printf("\n");
    return 0;
}
