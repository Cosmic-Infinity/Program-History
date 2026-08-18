#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int bin_search(int arr[], int n, int val);
int *generate_arr(int n);
int *find_time(int n);

int main()
{
    int itr[] = {10000, 100000, 1000000, 10000000, 100000000}; // keep sizes than (2^32)/2
    int found[5][3];

    for (int i = 0; i < 5; i++)
    {
        int *times = find_time(itr[i]);
        found[i][0] = times[0];
        found[i][1] = times[1];
        found[i][2] = times[2];
        free(times);
    }

    printf("Iterations\tBest Case\tWorst Case\tAverage Case\n");
    printf("------------------------------------------------------------\n");
    for (int i = 0; i < 5; i++)
        printf("%-10d\t%-10d\t%-10d\t%-10d\n", itr[i], found[i][0], found[i][1], found[i][2]);

    return 0;
}

int *generate_arr(int n)
{
    int *arr = (int *)malloc(n * sizeof(int));
    if (arr == NULL)
        return NULL;
    for (int i = 0; i < n; i++)
        arr[i] = i;
    return arr;
}

int *find_time(int n)
{
    int *arr = generate_arr(n);
    if (arr == NULL)
    {
        fprintf(stderr, "Memory allocation failed for array size %d\n", n);
        return NULL;
    }

    int *found = malloc(3 * sizeof(int));
    if (found == NULL)
    {
        free(arr);
        return NULL;
    }

    clock_t start, end;

    int b = arr[(n - 1) / 2], w = 0;
    int a = b + 10;

    int count = 0;
    for (int i = 0; i < 100; i++)
        count += bin_search(arr, n, b);
    found[0] = count; // Store the total iterations for best case

    count = 0;
    for (int i = 0; i < 100; i++)
        count += bin_search(arr, n, w);
    found[1] = count; // Store the total iterations for worst case

    count = 0;
    for (int i = 0; i < 100; i++)
        count += bin_search(arr, n, rand() % n);
    found[2] = count; // Store the total iterations for average case

    free(arr); // Free the generated array
    return found;
}

int bin_search(int arr[], int n, int val)
{
    int lp = 0, hp = n - 1;
    int mp = 0;
    int iteration_count = 0; // Initialize iteration count if needed
    while (lp <= hp)
    {
        iteration_count++; // Increment iteration count
        mp = (lp + hp) / 2;
        if (arr[mp] == val)
        {
            return iteration_count; // Return index where value was found
        }
        else if (arr[mp] < val)
            lp = mp + 1;
        else
            hp = mp - 1;
    }
    return iteration_count;
}