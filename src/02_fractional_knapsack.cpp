/*
Divisible cargo loading
Input: n capacity; n lines: name weight value. n<=100; names have no spaces.
Method: Greedy fractional knapsack; selection sort makes this version O(n^2) time and O(n) storage.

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

struct Item
{
    char name[50];
    double weight;
    double value;
    double valuePerUnit;
};
Item items[100];

int main(void)
{
    int numberOfItems = readNumber(0, 100);
    double capacity;
    if (scanf("%lf", &capacity) != 1 || !isfinite(capacity) || capacity < 0 || capacity > 1000000)
    {
        fprintf(stderr, "Invalid capacity.\n");
        return 1;
    }

    for (int i = 0; i < numberOfItems; i++)
    {
        if (scanf("%49s %lf %lf", items[i].name, &items[i].weight, &items[i].value) != 3 ||
            !isfinite(items[i].weight) || !isfinite(items[i].value) || items[i].weight <= 0 ||
            items[i].weight > 1000000 || items[i].value < 0 || items[i].value > 1000000)
        {
            fprintf(stderr, "Invalid item.\n");
            return 1;
        }
        items[i].valuePerUnit = items[i].value / items[i].weight;
    }

    /* Selection sort: put the highest value-per-unit item first. */
    for (int i = 0; i < numberOfItems - 1; i++)
    {
        int best = i;
        for (int j = i + 1; j < numberOfItems; j++)
        {
            if (items[j].valuePerUnit > items[best].valuePerUnit)
                best = j;
        }
        Item temporary = items[i];
        items[i] = items[best];
        items[best] = temporary;
    }

    double totalValue = 0;
    for (int i = 0; i < numberOfItems && capacity > 0; i++)
    {
        double amountTaken;
        if (items[i].weight <= capacity)
            amountTaken = items[i].weight;
        else
            amountTaken = capacity;

        double fraction = amountTaken / items[i].weight;
        totalValue = totalValue + fraction * items[i].value;
        capacity = capacity - amountTaken;
        printf("%s: fraction=%.3f, weight=%.3f\n", items[i].name, fraction, amountTaken);
    }
    printf("Total value: %.3f\n", totalValue);
    return 0;
}
