
#include "metrics.h"
#include <stdio.h>

void calculate_metrics(PCB processes[], size_t count)
{
    for (size_t i = 0; i < count; i++)
    {
        processes[i].turnaround_time =
            processes[i].completion_time - processes[i].arrival_time;

        processes[i].waiting_time =
            processes[i].turnaround_time - processes[i].burst_time;
    }
}

void print_metrics(const PCB processes[], size_t count)
{
    if (processes == NULL || count == 0)
    {
        printf("No processes to display.\n");
        return;
    }

    long long total_wt = 0;
    long long total_tat = 0;

    printf("\n");
    printf("PID\tAT\tBT\tWT\tTAT\n");

    for (size_t i = 0; i < count; i++)
    {
        printf("P%d\t%d\t%d\t%d\t%d\n",
               processes[i].pid,
               processes[i].arrival_time,
               processes[i].burst_time,
               processes[i].waiting_time,
               processes[i].turnaround_time);

        total_wt += processes[i].waiting_time;
        total_tat += processes[i].turnaround_time;
    }

    double average_wt = (double)total_wt / count;
    double average_tat = (double)total_tat / count;

    printf("\nAverage Waiting Time: %.2f\n", average_wt);
    printf("Average Turnaround Time: %.2f\n", average_tat);
}
