#include <stdio.h>
#include <stdlib.h>
#include <time.h>

long long comparisons = 0;

void merge(int arr[], int l, int m, int r)
{
    int i, j, k;
    int n1 = m - l + 1;
    int n2 = r - m;

    int L[n1], R[n2];

    for (i = 0; i < n1; i++)
        L[i] = arr[l + i];
    for (j = 0; j < n2; j++)
        R[j] = arr[m + 1 + j];

    i = 0;
    j = 0;
    k = l;
    while (i < n1 && j < n2)
    {
        comparisons++;
        if (L[i] <= R[j])
        {
            arr[k] = L[i];
            i++;
        }
        else
        {
            arr[k] = R[j];
            j++;
        }
        k++;
    }

    while (i < n1)
    {
        arr[k] = L[i];
        i++;
        k++;
    }

    while (j < n2)
    {
        arr[k] = R[j];
        j++;
        k++;
    }
}

void mergeSort(int arr[], int l, int r)
{
    if (l < r)
    {
        int m = l + (r - l) / 2;
        mergeSort(arr, l, m);
        mergeSort(arr, m + 1, r);
        merge(arr, l, m, r);
    }
}

void process_file(const char *inputFile, const char *outputFile)
{
    FILE *in = fopen(inputFile, "r");
    if (in == NULL)
    {
        printf("Error opening input file: %s\n", inputFile);
        return;
    }

    int arr[500];
    int n = 0;
    while (fscanf(in, "%d", &arr[n]) != EOF && n < 500)
    {
        n++;
    }
    fclose(in);

    printf("Before Sorting: ");
    for (int i = 0; i < n; i++)
    {
        printf("%d ", arr[i]);
    }
    printf("\n");

    comparisons = 0;
    clock_t start = clock();
    mergeSort(arr, 0, n - 1);
    clock_t end = clock();

    FILE *out = fopen(outputFile, "w");
    if (out == NULL)
    {
        printf("Error opening output file: %s\n", outputFile);
        return;
    }

    printf("After Sorting: ");
    for (int i = 0; i < n; i++)
    {
        fprintf(out, "%d ", arr[i]);
        printf("%d ", arr[i]);
    }
    printf("\n");
    fclose(out);

    double time_spent = ((double)(end - start) / CLOCKS_PER_SEC) * 1e9;

    printf("Number of Comparisons: %lld\n", comparisons);
    printf("Execution Time: %.2f nanoseconds\n", time_spent);
}

int main()
{
    int choice;
    while (1)
    {
        printf("\nMAIN MENU (MERGE SORT)\n");
        printf("1. Ascending Data\n");
        printf("2. Descending Data\n");
        printf("3. Random Data\n");
        printf("4. ERROR (EXIT)\n");
        printf("Enter option: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            process_file("inAsce.dat", "outMergeAsce.dat");
            break;
        case 2:
            process_file("inDesc.dat", "outMergeDesc.dat");
            break;
        case 3:
            process_file("inRand.dat", "outMergeRand.dat");
            break;
        case 4:
            printf("Exiting...\n");
            exit(0);
        default:
            printf("Invalid option!\n");
        }
    }
    return 0;
}
