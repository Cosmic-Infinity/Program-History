/*
10.1 Aim of the program: Write a program to implement randomized quicksort.
Explain the expected time complexity of this algorithm.
*/

#include <stdio.h>
#include <stdlib.h>

void swap(int* a, int* b);
int partition(int arr[], int low, int high);
void quicksort(int arr[], int low, int high);
int main() {
    int arr[] = {5, 2, 9, 1, 5, 6, -3, 10, 0, 4};

    int n = sizeof(arr) / sizeof(arr[0]);
    quicksort(arr, 0, n - 1);
    printf("Sorted array: \n");
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

void swap(int* a, int* b) {
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

int partition(int arr[], int low, int high) {
    int rand_indx = low + rand() % (high - low + 1);
    int pivot = arr[rand_indx];
    swap(&arr[rand_indx], &arr[high]);
    int i = (low - 1);
    for (int j = low; j <= high - 1; j++) {
        if (arr[j] < pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return (i + 1);
}

void quicksort(int arr[], int low, int high) {
    if (low < high) {
        int p_ind = partition(arr, low, high);
        quicksort(arr, low, p_ind - 1);
        quicksort(arr, p_ind + 1, high);
    }
}
