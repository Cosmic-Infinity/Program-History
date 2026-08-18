#include <stdio.h>
#include <stdlib.h>

typedef struct Node
{
    char name;
    int at;           // Arrival time
    int bt;           // Burst time
    int remaining_bt; // Remaining burst time
    int ct;           // Completion time
} node;

void input_processes(node[], int *, int *);
int main()
{
    node arr[100];
    int n = 0;
    int time_quantum = 0;
    input_processes(arr, &n, &time_quantum);

    int current_time = 0;
    int completed = 0;
    int queue[100];
    int front = 0, rear = 0;
    int visited[100] = {0};

    queue[rear++] = 0;
    visited[0] = 1;

    printf("PID\tAT\tBT\tCT\tTAT\tWT\n");

    while (completed < n)
    {
        if (front < rear)
        {
            int index = queue[front++];

            if (arr[index].remaining_bt > time_quantum)
            {
                current_time = current_time > arr[index].at ? current_time : arr[index].at;
                current_time += time_quantum;
                arr[index].remaining_bt -= time_quantum;

                for (int i = 0; i < n; i++)
                {
                    if (i != index && !visited[i] && arr[i].at <= current_time)
                    {
                        queue[rear++] = i;
                        visited[i] = 1;
                    }
                }

                queue[rear++] = index;
            }
            else
            {
                current_time = current_time > arr[index].at ? current_time : arr[index].at;
                current_time += arr[index].remaining_bt;
                arr[index].remaining_bt = 0;
                arr[index].ct = current_time;

                int tat = arr[index].ct - arr[index].at;
                int wt = tat - arr[index].bt;
                printf("%c\t%d\t%d\t%d\t%d\t%d\n", arr[index].name, arr[index].at, arr[index].bt, arr[index].ct, tat, wt);

                completed++;
                for (int i = 0; i < n; i++)
                {
                    if (i != index && !visited[i] && arr[i].at <= current_time)
                    {
                        queue[rear++] = i;
                        visited[i] = 1;
                    }
                }
            }
        }
        else
        {
            for (int i = 0; i < n; i++)
            {
                if (!visited[i])
                {
                    queue[rear++] = i;
                    visited[i] = 1;
                    break;
                }
            }
        }
    }

    return 0;
}

void input_processes(node arr[], int *n, int *time_quantum)
{
    printf("Enter the time quantum: ");
    scanf("%d", time_quantum);

    while (1)
    {
        char inp;
        int tm;
        printf("Enter process ID as character | Enter n to stop: ");
        scanf(" %c", &inp);
        if (inp != 'n')
        {
            arr[*n].name = inp;
            printf("Enter process Arrival time in ms: ");
            scanf("%d", &tm);
            arr[*n].at = tm;
            printf("Enter process Burst time in ms: ");
            scanf("%d", &tm);
            arr[*n].bt = tm;
            arr[*n].remaining_bt = tm;
            arr[*n].ct = 0;
            (*n)++;
        }
        else
            break;
        while (getchar() != '\n')
            ;
    }
}
