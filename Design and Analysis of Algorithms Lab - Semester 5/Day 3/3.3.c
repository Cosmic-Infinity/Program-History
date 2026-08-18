#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 400

// Global counters
long long compares = 0;
int worstParts = 0;
int bestParts = 0;
int totalParts = 0;

// Swap two integers
void swap(int *a, int *b)
{
    int t = *a;
    *a = *b;
    *b = t;
}

// Partition for Quick Sort
int partition(int arr[], int low, int high)
{
    int pivot = arr[high];
    int i = (low - 1);

    for (int j = low; j <= high - 1; j++)
    {
        compares++;
        if (arr[j] < pivot)
        {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return (i + 1);
}

// Quick Sort
void qSort(int arr[], int low, int high)
{
    if (low < high)
    {
        totalParts++;
        int pi = partition(arr, low, high);

        if (pi == low || pi == high)
        {
            worstParts++;
        }

        int mid = low + (high - low) / 2;
        if (pi == mid)
        {
            bestParts++;
        }

        qSort(arr, low, pi - 1);
        qSort(arr, pi + 1, high);
    }
}

// Read integers from a file
void readFile(const char *fname, int arr[], int *n)
{
    FILE *f = fopen(fname, "r");
    if (f == NULL)
    {
        printf("Error opening %s\n", fname);
        *n = 0;
        return;
    }
    *n = 0;
    while (fscanf(f, "%d", &arr[*n]) != EOF)
    {
        (*n)++;
    }
    fclose(f);
}

// Write integers to a file
void writeFile(const char *fname, int arr[], int n)
{
    FILE *f = fopen(fname, "w");
    if (f == NULL)
    {
        printf("Error writing to %s\n", fname);
        return;
    }
    for (int i = 0; i < n; i++)
    {
        fprintf(f, "%d ", arr[i]);
    }
    fprintf(f, "\n");
    fclose(f);
}

// Print file content
void printFile(const char *fname)
{
    FILE *f = fopen(fname, "r");
    if (f == NULL)
    {
        printf("Cannot open %s\n", fname);
        return;
    }
    int val;
    while (fscanf(f, "%d", &val) != EOF)
    {
        printf("%d ", val);
    }
    printf("\n");
    fclose(f);
}

// Create input files
void createInputs()
{
    FILE *f_asc = fopen("inAsce.dat", "w");
    FILE *f_desc = fopen("inDesc.dat", "w");
    FILE *f_rand = fopen("inRand.dat", "w");

    if (!f_asc || !f_desc || !f_rand)
    {
        printf("Error creating input files.\n");
        return;
    }

    srand(time(NULL));
    for (int i = 0; i < SIZE; i++)
    {
        fprintf(f_asc, "%d ", i + 1);
        fprintf(f_desc, "%d ", SIZE - i);
        fprintf(f_rand, "%d ", rand() % 1000);
    }

    fclose(f_asc);
    fclose(f_desc);
    fclose(f_rand);
}

// Run a sort task
void run(const char *inFile, const char *outFile)
{
    int arr[SIZE];
    int n = 0;

    readFile(inFile, arr, &n);
    if (n == 0)
        return;

    printf("Before: ");
    printFile(inFile);

    compares = 0;
    worstParts = 0;
    bestParts = 0;
    totalParts = 0;

    qSort(arr, 0, n - 1);

    writeFile(outFile, arr, n);

    printf("After: ");
    printFile(outFile);

    printf("Comparisons: %lld\n", compares);

    if (totalParts > 0 && ((double)worstParts / totalParts) > 0.8)
    {
        printf("Scenario: Worst-case\n");
    }
    else
    {
        printf("Scenario: Best/Avg-case\n");
    }
}

int main()
{
    createInputs();
    int choice;

    while (1)
    {
        printf("\nMAIN MENU (QUICK SORT)\n");
        printf("1. Ascending Data\n");
        printf("2. Descending Data\n");
        printf("3. Random Data\n");
        printf("4. ERROR (EXIT)\n");
        printf("Enter option: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            run("inAsce.dat", "outAsce.dat");
            break;
        case 2:
            run("inDesc.dat", "outDesc.dat");
            break;
        case 3:
            run("inRand.dat", "outRand.dat");
            break;
        case 4:
            exit(0);
        default:
            printf("Invalid\n");
        }
    }
    return 0;
}
