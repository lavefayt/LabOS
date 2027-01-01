#include "scheduler.h"
#include <limits.h>

int fcfs(PCB processes[], size_t count, GanttChart *chart)
{
    if (!processes || !count || !chart || chart->count != 0)
        return -1;

    int now = 0;
    for (size_t done = 0; done < count; ++done) {
        // Select by pointer so the results table keeps the original row order.
        PCB *next = NULL;
        for (size_t i = 0; i < count; ++i) {
            PCB *p = &processes[i];
            if (p->remaining_time == 0)
                continue;
            if (!next || p->arrival_time < next->arrival_time ||
                (p->arrival_time == next->arrival_time && p->pid < next->pid))
                next = p;
        }
        if (!next || next->remaining_time != next->burst_time || next->burst_time <= 0)
            return -1;

        if (now < next->arrival_time) {
            if (gantt_add(chart, GANTT_IDLE_PID, now, next->arrival_time) != 0)
                return -1;
            now = next->arrival_time;
        }
        if (next->burst_time > INT_MAX - now)
            return -1;
        int end = now + next->burst_time;
        if (gantt_add(chart, next->pid, now, end) != 0)
            return -1;
        next->completion_time = end;
        next->remaining_time = 0;
        now = end;
    }
    return 0;
}
