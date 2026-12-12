/*
Divide-and-conquer work estimator
Input: a b p depth: T(b^d)=a*T(b^(d-1))+(b^d)^p, T(1)=1. a<=16, 2<=b<=16, p<=8, depth<=20.
Method: Recursion-tree expansion and iterative evaluation: O(depth) arithmetic operations.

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

int main(void)
{
    int branches = readNumber(1, 16);
    int divisor = readNumber(2, 16);
    int power = readNumber(0, 8);
    int depth = readNumber(0, 20);

    /* Model: T(n) = branches*T(n/divisor) + n^power, T(1)=1.
       Start with n = divisor^depth, so division is exact at every level. */
    double inputSize = pow((double)divisor, depth);
    double expansionTotal = 0;
    for (int level = 0; level < depth; level++)
    {
        double nodes = pow((double)branches, level);
        double subproblemSize = pow((double)divisor, depth - level);
        double levelWork = nodes * pow(subproblemSize, power);
        expansionTotal += levelWork;
        printf("Level %d: nodes=%.12g, size=%.12g, work=%.12g\n", level, nodes, subproblemSize,
               levelWork);
    }
    double leafWork = pow((double)branches, depth);
    expansionTotal += leafWork;

    /* Independently calculate T(1), T(divisor), T(divisor^2), ... */
    double iterativeTotal = 1;
    for (int level = 1; level <= depth; level++)
    {
        double size = pow((double)divisor, level);
        iterativeTotal = branches * iterativeTotal + pow(size, power);
    }
    printf("Input size n: %.12g\nLeaf work: %.12g\n", inputSize, leafWork);
    printf("Expansion total: %.12g\nIterative recurrence total: %.12g\n", expansionTotal,
           iterativeTotal);

    /* Comparing a against b^p identifies the Master-theorem case for f(n)=n^p. */
    long long divisorToPower = 1;
    for (int i = 0; i < power; i++)
        divisorToPower *= divisor;
    if (branches > divisorToPower)
        printf("Master case 1: Theta(n^(log_b(a))).\n");
    else if (branches == divisorToPower)
        printf("Master case 2: Theta(n^p log n).\n");
    else
        printf("Master case 3: Theta(n^p).\n");
    return 0;
}
