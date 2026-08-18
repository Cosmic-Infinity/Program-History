#include <stdio.h>

void findTimes(int n, int p[], int a[], int b[], int w[], int t[])
{
    int completed = 0, time = 0, minBurst, index;
    int done[n]; // Tracks completed processes
    for (int i = 0; i < n; i++)
        done[i] = 0;

    while (completed < n)
    {
        minBurst = 1e9;
        index = -1;

        // Find the shortest job that has arrived and is not done
        for (int i = 0; i < n; i++)
        {
            if (a[i] <= time && done[i] == 0 && b[i] < minBurst)
            {
                minBurst = b[i];
                index = i;
            }
        }

        if (index != -1)
        {
            time += b[index];
            w[index] = time - a[index] - b[index]; // Waiting time
            t[index] = time - a[index];            // Turnaround time
            done[index] = 1;                       // Mark process as completed
            completed++;
        }
        else
        {
            time++; // No process available, increment time
        }
    }
}

void printResults(int n, int p[], int a[], int b[], int w[], int t[])
{
    printf("P\tA\tB\tW\tT\n");
    for (int i = 0; i < n; i++)
    {
        printf("%d\t%d\t%d\t%d\t%d\n", p[i], a[i], b[i], w[i], t[i]);
    }
}

int main()
{
    int n;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    int p[n], a[n], b[n], w[n], t[n];

    printf("Enter arrival and burst times:\n");
    for (int i = 0; i < n; i++)
    {
        printf("Process %d:\n", i + 1);
        printf("Arrival time: ");
        scanf("%d", &a[i]);
        printf("Burst time: ");
        scanf("%d", &b[i]);
        p[i] = i + 1;
    }

    findTimes(n, p, a, b, w, t);
    printResults(n, p, a, b, w, t);

    return 0;
}
