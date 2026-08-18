/*
5.1 Aim of the program: Write a program to find the maximum profit nearest to but not
exceeding the given knapsack capacity using the Fractional Knapsack algorithm.

Notes: Declare a structure ITEM having data members id, profit, weight and
profit_weight_ratio. Apply heap sort technique to sort the items in non-increasing order,
according to their profit /weight.
Input:

Enter the number of items: 3
Enter the profit and weight of item no 1: 27 16
Enter the profit and weight of item no 2: 14 12
Enter the profit and weight of item no 3: 26 13
Enter the capacity of knapsack:18

Output:

Item No Profit Weight Amount to be taken
3 26.000000 13.000000 1.000000
1 27.000000 16.000000 0.312500
2 14.000000 12.000000 0.000000
Maximum profit: 34.437500
*/

#include <stdio.h>
#include <stdlib.h>

typedef struct
{
    int id;
    double p;
    double w;
    double pw;
} ITEM;

void swap(ITEM *a, ITEM *b)
{
    ITEM temp = *a;
    *a = *b;
    *b = temp;
}

void heapify(ITEM arr[], int n, int i)
{
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && arr[left].pw > arr[largest].pw)
        largest = left;

    if (right < n && arr[right].pw > arr[largest].pw)
        largest = right;

    if (largest != i)
    {
        swap(&arr[i], &arr[largest]);
        heapify(arr, n, largest);
    }
}

void heap_sort(ITEM arr[], int n)
{
    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(arr, n, i);
    for (int i = n - 1; i > 0; i--)
    {
        swap(&arr[0], &arr[i]);
        heapify(arr, i, 0);
    }
}

double fractional(ITEM items[], int n, double capacity)
{
    double total_p = 0.0;
    printf("Item No.\tProfit\t\t\tweight\t\t\tAmount to take\n");
    for (int i = n - 1; i >= 0; i--)
    {
        if (capacity <= 0)
        {
            printf("%d\t\t%.6f\t\t%.6f\t\t0.000000\n", items[i].id, items[i].p, items[i].w);
        }

        else if (items[i].w <= capacity)
        {
            total_p += items[i].p;
            capacity -= items[i].w;
            printf("%d\t\t%.6f\t\t%.6f\t\t1.000000\n", items[i].id, items[i].p, items[i].w);
        }
        else
        {
            double fraction = capacity / items[i].w;
            total_p += items[i].p * fraction;
            printf("%d\t\t%.6f\t\t%.6f\t\t%.6f\n", items[i].id, items[i].p, items[i].w, fraction);
            capacity = 0; // knapsack is full
        }
    }
    return total_p;
}

int main()
{
    int n;
    double capacity;

    printf("Enter no. of items: ");
    scanf("%d", &n);

    ITEM *items = (ITEM *)malloc(n * sizeof(ITEM));

    for (int i = 0; i < n; i++)
    {
        items[i].id = i + 1;
        printf("Enter profit and weight of item no. %d: ", i + 1);
        scanf("%lf %lf", &items[i].p, &items[i].w);
        items[i].pw = items[i].p / items[i].w;
    }

    printf("Enter capacity of knapsack: ");
    scanf("%lf", &capacity);

    heap_sort(items, n);

    double max_p = fractional(items, n, capacity);
    printf("Max. profit: %.6f\n", max_p);

    free(items);
    return 0;
}

/* OUPUT:

infinity@Silverstar:~$ gcc 5.1.c
infinity@Silverstar:~$ ./a.out
Enter no. of items: 3
Enter the profit and weight of item no. 1: 27 16
Enter the profit and weight of item no. 2: 14 12
Enter the profit and weight of item no. 3: 26 13
Enter the capacity of knapsack: 18
Item No.        Profit               Weight              Amount to take
3               26.000000               13.000000               1.000000
1               27.000000               16.000000               0.312500
2               14.000000               12.000000               0.000000
Max. profit: 34.437500

*/