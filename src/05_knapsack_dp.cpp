/*
Equipment packing with indivisible items
Input: n capacity; n lines: name integer_weight value. n<=100, capacity<=1000.
Method: 0/1 dynamic programming: O(nW) time and space; pseudo-polynomial in capacity W.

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

char itemName[100][50];
int itemWeight[100], itemValue[100];
long long bestValue[101][1001];

int main(void)
{
    int numberOfItems = readNumber(0, 100);
    int capacity = readNumber(0, 1000);
    for (int i = 0; i < numberOfItems; i++)
    {
        if (scanf("%49s", itemName[i]) != 1)
            return 1;
        itemWeight[i] = readNumber(1, 1000000);
        itemValue[i] = readNumber(0, 1000000);
    }

    /* Row i means: only the first i items are available.
       Column space means: the bag has this much capacity. */
    for (int i = 1; i <= numberOfItems; i++)
    {
        for (int space = 0; space <= capacity; space++)
        {
            long long leaveItem = bestValue[i - 1][space];
            bestValue[i][space] = leaveItem;

            if (itemWeight[i - 1] <= space)
            {
                int remainingSpace = space - itemWeight[i - 1];
                long long takeItem = itemValue[i - 1] + bestValue[i - 1][remainingSpace];
                if (takeItem > leaveItem)
                    bestValue[i][space] = takeItem;
            }
        }
    }

    /* Trace the table backwards to recover the selected items. */
    int chosen[100], chosenCount = 0, space = capacity;
    for (int i = numberOfItems; i >= 1; i--)
    {
        if (bestValue[i][space] != bestValue[i - 1][space])
        {
            chosen[chosenCount++] = i - 1;
            space -= itemWeight[i - 1];
        }
    }
    printf("Maximum value: %lld\nSelected:", bestValue[numberOfItems][capacity]);
    for (int i = chosenCount - 1; i >= 0; i--)
        printf(" %s", itemName[chosen[i]]);
    printf("\nTotal weight: %d\n", capacity - space);
    return 0;
}
