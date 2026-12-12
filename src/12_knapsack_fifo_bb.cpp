/*
Budget selection using FIFO branch and bound
Input: n capacity; n lines: name positive_integer_weight value. n<=20; capacity<=1000000.
Method: FIFO branch and bound with fractional upper bounds: exponential worst case; bounded array
queue.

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

const int MAX_ITEMS = 20;
const int MAX_QUEUE = 100000;
struct Item
{
    char name[50];
    int weight;
    int value;
};
struct State
{
    int nextItem;
    int usedWeight;
    long long value;
    int selected[MAX_ITEMS];
};
Item items[MAX_ITEMS];
State waiting[MAX_QUEUE];
int numberOfItems, capacity;
int queueFront = 0, queueRear = 0, queueCount = 0;

void enqueue(State state)
{
    if (queueCount == MAX_QUEUE)
    {
        fprintf(stderr, "Queue limit reached. Try fewer items; no optimality claim is made.\n");
        exit(1);
    }
    waiting[queueRear] = state;
    queueRear = (queueRear + 1) % MAX_QUEUE;
    queueCount++;
}

State dequeue(void)
{
    State state = waiting[queueFront];
    queueFront = (queueFront + 1) % MAX_QUEUE;
    queueCount--;
    return state;
}

/* Allow a fraction of the next item. This relaxed problem gives an upper
   bound: the indivisible solution cannot earn more than this estimate. */
long long upperBound(State state)
{
    long long estimate = state.value;
    int space = capacity - state.usedWeight;
    for (int i = state.nextItem; i < numberOfItems && space > 0; i++)
    {
        if (items[i].weight <= space)
        {
            estimate += items[i].value;
            space -= items[i].weight;
        }
        else
        {
            /* Round upward with integer arithmetic, never below the true bound. */
            long long numerator = 1LL * items[i].value * space;
            estimate += (numerator + items[i].weight - 1) / items[i].weight;
            break;
        }
    }
    return estimate;
}

int main(void)
{
    numberOfItems = readNumber(0, MAX_ITEMS);
    capacity = readNumber(0, 1000000);
    for (int i = 0; i < numberOfItems; i++)
    {
        if (scanf("%49s", items[i].name) != 1)
            return 1;
        items[i].weight = readNumber(1, 1000000);
        items[i].value = readNumber(0, 1000000);
    }

    /* Sort by value/weight, without floating-point comparison. */
    for (int i = 0; i < numberOfItems - 1; i++)
    {
        int best = i;
        for (int j = i + 1; j < numberOfItems; j++)
        {
            if (1LL * items[j].value * items[best].weight >
                1LL * items[best].value * items[j].weight)
                best = j;
        }
        Item temporary = items[i];
        items[i] = items[best];
        items[best] = temporary;
    }

    State start = {};
    enqueue(start);
    long long bestValue = 0, expanded = 0;
    int bestSelection[MAX_ITEMS] = {0};

    /* FIFO: remove the oldest waiting state, not the highest-bound state. */
    while (queueCount > 0)
    {
        State current = dequeue();
        if (current.nextItem == numberOfItems || upperBound(current) <= bestValue)
            continue;
        expanded++;
        int item = current.nextItem;

        /* Branch 1: take this item, if it fits. */
        if (items[item].weight <= capacity - current.usedWeight)
        {
            State take = current;
            take.nextItem++;
            take.usedWeight += items[item].weight;
            take.value += items[item].value;
            take.selected[item] = 1;
            if (take.value > bestValue)
            {
                bestValue = take.value;
                for (int i = 0; i < numberOfItems; i++)
                    bestSelection[i] = take.selected[i];
            }
            if (upperBound(take) > bestValue)
                enqueue(take);
        }

        /* Branch 2: leave this item. */
        State leave = current;
        leave.nextItem++;
        if (upperBound(leave) > bestValue)
            enqueue(leave);
    }

    printf("Maximum value: %lld\nSelected:", bestValue);
    for (int i = 0; i < numberOfItems; i++)
        if (bestSelection[i])
            printf(" %s", items[i].name);
    printf("\nExpanded states: %lld\n", expanded);
    return 0;
}
