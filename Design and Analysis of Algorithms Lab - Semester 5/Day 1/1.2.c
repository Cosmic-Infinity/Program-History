// 1.2 Write a program to store random numbers into an array of n integers, where the array
//  must contains some duplicates. Do the following:
// a) Find out the total number of duplicate elements.
// b) Find out the most repeating element in the array.

#include <stdio.h>
#include <limits.h>

int freq(int[], int, int);

int main()
{
    int n = 0;
    int maxf = 0;
    int totaldup = 0;
    int currentfreq = 0;
    printf("Enter size of array : ");
    scanf("%d", &n);
    int a[n];
    printf("Enter %d numbers : ", n);
    for (int i = 0; i < n; i++)
    {
        scanf("%d", &a[i]);
    }

    for (int i = 0; i < n; i++)
    {
        if (a[i] == INT_MAX)
            continue;
        currentfreq = freq(a, a[i], n);
        if (currentfreq > 1)
            totaldup += currentfreq - 1;
        if (currentfreq > maxf)
            maxf = currentfreq;
    }

    printf("Number of duplicates : %d\n", totaldup);
    printf("Maximum number of duplicates is : %d", maxf);

    return 0;
}

int freq(int a[], int num, int size)
{
    int count = 0;
    for (int i = 0; i < size; i++)
    {
        if (a[i] == num)
        {
            count++;
            a[i] = INT_MAX;
        }
    }
    return count;
}