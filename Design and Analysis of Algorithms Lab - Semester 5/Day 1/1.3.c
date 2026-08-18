
// 1.3 Write a program to rearrange the elements of an array of n integers such that all even
// numbers are followed by all odd numbers. How many different ways you can solve this
// problem. Write your approaches & strategy for solving this problem.

#include <stdio.h>

void printArray(int arr[], int n)
{
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

void approach1(int arr[], int n)
{
    printf("Approach 1 - Two Pointer:\n");
    int left = 0, right = n - 1;

    while (left < right)
    {
        while (left < right && arr[left] % 2 == 0)
            left++;

        while (left < right && arr[right] % 2 == 1)
            right--;

        if (left < right)
        {
            int temp = arr[left];
            arr[left] = arr[right];
            arr[right] = temp;
            left++;
            right--;
        }
    }
}

void approach2(int arr[], int n)
{
    printf("Approach 2 - Stable Partitioning:\n");
    int temp[n];
    int index = 0;

    for (int i = 0; i < n; i++)
        if (arr[i] % 2 == 0)
            temp[index++] = arr[i];

    for (int i = 0; i < n; i++)
        if (arr[i] % 2 == 1)
            temp[index++] = arr[i];

    for (int i = 0; i < n; i++)
        arr[i] = temp[i];
}

void approach3(int arr[], int n)
{
    printf("Approach 3 - In-place Rotation:\n");
    int i = 0;
    while (i < n)
    {
        if (arr[i] % 2 == 1)
        {
            int temp = arr[i];
            for (int j = i; j < n - 1; j++)
                arr[j] = arr[j + 1];
            arr[n - 1] = temp;
            n--;
        }
        else
            i++;
    }
}

void approach4(int arr[], int n)
{
    printf("Approach 4 - Counting:\n");
    int evenCount = 0;

    for (int i = 0; i < n; i++)
        if (arr[i] % 2 == 0)
            evenCount++;

    int temp[n];
    int evenIndex = 0, oddIndex = evenCount;

    for (int i = 0; i < n; i++)
        if (arr[i] % 2 == 0)
            temp[evenIndex++] = arr[i];
        else
            temp[oddIndex++] = arr[i];

    for (int i = 0; i < n; i++)
        arr[i] = temp[i];
}

int main()
{
    int original[] = {4, 1, -6, 7, 2, 8, 3, 3, 3, 6};
    int n = 10;

    printf("Original array: ");
    printArray(original, n);
    printf("\n");

    int arr1[10];
    for (int i = 0; i < n; i++)
        arr1[i] = original[i];
    approach1(arr1, n);
    printf("Result: ");
    printArray(arr1, n);
    printf("\n");

    int arr2[10];
    for (int i = 0; i < n; i++)
        arr2[i] = original[i];
    approach2(arr2, n);
    printf("Result: ");
    printArray(arr2, n);
    printf("\n");

    int arr3[10];
    for (int i = 0; i < n; i++)
        arr3[i] = original[i];
    approach3(arr3, n);
    printf("Result: ");
    printArray(arr3, n);
    printf("\n");

    int arr4[10];
    for (int i = 0; i < n; i++)
        arr4[i] = original[i];
    approach4(arr4, n);
    printf("Result: ");
    printArray(arr4, n);

    return 0;
}