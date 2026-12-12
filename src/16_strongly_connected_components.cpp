/*
Mutually reachable service clusters
Input: n m (n<=100); m directed edges u v.
Method: Kosaraju two-pass DFS with adjacency matrices: O(V^2 + E) time, O(V^2) space.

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
int graph[100][100], reversedGraph[100][100];
int visited[100], finishOrder[100], finishCount = 0;

/* First DFS: record vertices only AFTER exploring their outgoing neighbors. */
void recordFinishOrder(int vertex)
{
    visited[vertex] = 1;
    for (int next = 0; next < numberOfVertices; next++)
    {
        if (graph[vertex][next] && !visited[next])
            recordFinishOrder(next);
    }
    finishOrder[finishCount++] = vertex;
}

/* Second DFS: follow reversed edges to collect one strongly connected component. */
void collectComponent(int vertex, int member[])
{
    visited[vertex] = 1;
    member[vertex] = 1;
    for (int next = 0; next < numberOfVertices; next++)
    {
        if (reversedGraph[vertex][next] && !visited[next])
            collectComponent(next, member);
    }
}

int main(void)
{
    numberOfVertices = readNumber(1, 100);
    int numberOfEdges = readNumber(0, 10000);
    for (int i = 0; i < numberOfEdges; i++)
    {
        int from = readNumber(0, numberOfVertices - 1);
        int to = readNumber(0, numberOfVertices - 1);
        if (from == to)
        {
            fprintf(stderr, "Self-loops are not supported.\n");
            return 1;
        }
        graph[from][to] = 1;
        reversedGraph[to][from] = 1;
    }
    for (int vertex = 0; vertex < numberOfVertices; vertex++)
    {
        if (!visited[vertex])
            recordFinishOrder(vertex);
    }
    for (int vertex = 0; vertex < numberOfVertices; vertex++)
        visited[vertex] = 0;

    int componentCount = 0;
    for (int i = finishCount - 1; i >= 0; i--)
    {
        int vertex = finishOrder[i];
        if (!visited[vertex])
        {
            int member[100] = {0};
            collectComponent(vertex, member);
            printf("Cluster %d:", ++componentCount);
            for (int v = 0; v < numberOfVertices; v++)
                if (member[v])
                    printf(" %d", v);
            printf("\n");
        }
    }
    return 0;
}
