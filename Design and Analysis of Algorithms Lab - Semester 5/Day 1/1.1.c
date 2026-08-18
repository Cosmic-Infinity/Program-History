// 1.1 Write a program to store random numbers into an array of n integers and then find out
// the smallest and largest number stored in it. n is the user input.

#include <stdio.h>
#include <limits.h>

int main()
{
    int n = 0;
    int min = INT_MAX, max = INT_MIN;
    printf("Enter size of array : ");
    scanf("%d", &n);
    int a[n];
    printf("Enter %d numbers : ", n);
    for (int i = 0; i < n; i++)
    {
        scanf("%d", &a[i]);
        if (a[i] > max)
            max = a[i];
        if (a[i] < min)
            min = a[i];
    }

    printf("Maximum is : %d\n", max);
    printf("Minimum is : %d", min);

    return 0;
}