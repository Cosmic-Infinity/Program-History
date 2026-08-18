#include <stdio.h>
#include <stdlib.h>

void bubble_sort(int at[], int bt[], char name[], int n);

int main()
{
    char name[100];
    int at[100], bt[100];
    int i = 0;

    while (1)
    {
        char inp;
        int tm;
        printf("Enter process ID as character | Enter n to stop: ");
        scanf(" %c", &inp);
        if (inp != 'n')
        {
            name[i] = inp;

            printf("Enter process Arrival time in ms: ");
            scanf("%d", &tm);
            at[i] = tm;

            printf("Enter process Burst time in ms: ");
            scanf("%d", &tm);
            bt[i] = tm;

            bubble_sort(at, bt, name, i + 1);
            i++;
        }
        else
        {
            break;
        }
        while (getchar() != '\n')
            ; // Clear input buffer
    }

    printf("PID\tAT\tBT\tCT\tTAT\tWT\t\n");

    int comp_time = 0;

    for (int j = 0; j < i; j++)
    {
        if (at[j] > comp_time)
            comp_time = at[j];

        comp_time += bt[j];
        int tat = comp_time - at[j]; // Turnaround time
        int wt = tat - bt[j];        // Waiting time

        printf("%c\t%d\t%d\t%d\t%d\t%d\n", name[j], at[j], bt[j], comp_time, tat, wt);
    }

    return 0;
}

void bubble_sort(int at[], int bt[], char name[], int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            if (at[j] > at[j + 1])
            {
                // Swap arrival times
                int temp_at = at[j];
                at[j] = at[j + 1];
                at[j + 1] = temp_at;

                // Swap burst times
                int temp_bt = bt[j];
                bt[j] = bt[j + 1];
                bt[j + 1] = temp_bt;

                // Swap process names
                char temp_name = name[j];
                name[j] = name[j + 1];
                name[j + 1] = temp_name;
            }
        }
    }
}
