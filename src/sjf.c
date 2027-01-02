
#include "scheduler.h"

int sjf(PCB processes[], size_t count, GanttChart *chart)
{
    if (processes == NULL || chart == NULL)
    {
        return -1;
    }

    int current_time = 0;
    size_t completed = 0;

    while (completed < count)
    {
        int selected = -1;

        // Find the shortest available process
        for (size_t i = 0; i < count; i++)
        {
            if (processes[i].completion_time == -1 &&
                processes[i].arrival_time <= current_time)
            {
                if (selected == -1 ||
                    processes[i].burst_time < processes[selected].burst_time ||
                    (processes[i].burst_time == processes[selected].burst_time &&
                     processes[i].pid < processes[selected].pid))
                {
                    selected = (int)i;
                }
            }
        }

        // No process is available
        if (selected == -1)
        {
            int next_arrival = -1;

            for (size_t i = 0; i < count; i++)
            {
                if (processes[i].completion_time == -1)
                {
                    if (next_arrival == -1 ||
                        processes[i].arrival_time < next_arrival)
                    {
                        next_arrival = processes[i].arrival_time;
                    }
                }
            }

            if (next_arrival == -1)
            {
                return -1;
            }

            if (gantt_add(chart, GANTT_IDLE_PID,
                          current_time, next_arrival) != 0)
            {
                return -1;
            }

            current_time = next_arrival;
            continue;
        }

        // Run the selected process until completion
        int start_time = current_time;

        current_time += processes[selected].burst_time;

        processes[selected].remaining_time = 0;
        processes[selected].completion_time = current_time;

        if (gantt_add(chart, processes[selected].pid,
                      start_time, current_time) != 0)
        {
            return -1;
        }

        completed++;
    }

    return 0;
}
