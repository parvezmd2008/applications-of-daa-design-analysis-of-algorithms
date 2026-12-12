/*
Matrix computation cost planner
Input: n (1..100), then n+1 positive dimensions, each at most 100000.
Method: Matrix-chain DP: O(n^3) time, O(n^2) space.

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

int dimension[101];
long long minimumCost[100][100];
int splitAfter[100][100];

/* Print the parentheses saved in the split table. */
void printOrder(int first, int last)
{
    if (first == last)
    {
        printf("A%d", first + 1);
        return;
    }
    int split = splitAfter[first][last];
    printf("(");
    printOrder(first, split);
    printf(" x ");
    printOrder(split + 1, last);
    printf(")");
}

int main(void)
{
    int numberOfMatrices = readNumber(1, 100);
    for (int i = 0; i <= numberOfMatrices; i++)
        dimension[i] = readNumber(1, 100000);

    /* First solve chains of length 2, then 3, and so on. */
    for (int length = 2; length <= numberOfMatrices; length++)
    {
        for (int first = 0; first + length <= numberOfMatrices; first++)
        {
            int last = first + length - 1;
            minimumCost[first][last] = 1000000000000000000LL;

            /* Try every possible last multiplication. */
            for (int split = first; split < last; split++)
            {
                long long multiplyCost =
                    1LL * dimension[first] * dimension[split + 1] * dimension[last + 1];
                long long candidate =
                    minimumCost[first][split] + minimumCost[split + 1][last] + multiplyCost;
                if (candidate < minimumCost[first][last])
                {
                    minimumCost[first][last] = candidate;
                    splitAfter[first][last] = split;
                }
            }
        }
    }
    printf("Minimum scalar multiplications: %lld\nOrder: ", minimumCost[0][numberOfMatrices - 1]);
    printOrder(0, numberOfMatrices - 1);
    printf("\n");
    return 0;
}
