#include "scheduler.h"
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

// Keep checks active even when compiled with -DNDEBUG.
#define CHECK(condition) do { \
    if (!(condition)) { \
        fprintf(stderr, "%s:%d: check failed: %s\n", __FILE__, __LINE__, #condition); \
        exit(EXIT_FAILURE); \
    } \
} while (0)

// Test recorder only. Capacity lets each test choose when recording fails.
int gantt_add(GanttChart *chart, int pid, int start, int end)
{
    CHECK(start == (chart->count ? chart->intervals[chart->count - 1].end_time : 0));
    CHECK(end > start);
    if (chart->count >= chart->capacity)
        return -1;
    chart->intervals[chart->count++] = (ExecutionInterval){pid, start, end};
    return 0;
}

static void check(PCB rows[], size_t count, const ExecutionInterval expected[],
                  size_t length, int check_averages)
{
    ExecutionInterval recorded[8];
    GanttChart chart = {.intervals = recorded, .capacity = 8};
    PCB original[8];
    CHECK(count <= 8);
    reset_processes(rows, count);
    for (size_t i = 0; i < count; ++i)
        original[i] = rows[i];
    int result = fcfs(rows, count, &chart);
    CHECK(result == 0);
    CHECK(chart.count == length);
    for (size_t i = 0; i < length; ++i) {
        CHECK(recorded[i].pid == expected[i].pid);
        CHECK(recorded[i].start_time == expected[i].start_time);
        CHECK(recorded[i].end_time == expected[i].end_time);
    }

    double wt = 0, tat = 0;
    for (size_t i = 0; i < count; ++i) {
        PCB p = rows[i];
        CHECK(p.pid == original[i].pid && p.priority == original[i].priority);
        CHECK(p.arrival_time == original[i].arrival_time);
        CHECK(p.burst_time == original[i].burst_time && p.remaining_time == 0);
        CHECK(p.waiting_time == 0 && p.turnaround_time == 0);
        size_t j = 0;
        while (j < length && recorded[j].pid != p.pid)
            ++j;
        CHECK(j < length && recorded[j].start_time >= p.arrival_time);
        CHECK(recorded[j].end_time - recorded[j].start_time == p.burst_time);
        CHECK(p.completion_time == recorded[j].end_time);
        wt += recorded[j].start_time - p.arrival_time;
        tat += p.completion_time - p.arrival_time;
    }
    if (check_averages) {
        CHECK(wt / count == 5.75 && tat / count == 11.25);
        printf("Example: WT %.2f, TAT %.2f\n", wt / count, tat / count);
    }
}

int main(void)
{
    PCB example[] = {
        {.pid=1, .arrival_time=0, .burst_time=5, .priority=2},
        {.pid=2, .arrival_time=1, .burst_time=3, .priority=1},
        {.pid=3, .arrival_time=2, .burst_time=8, .priority=3},
        {.pid=4, .arrival_time=3, .burst_time=6, .priority=2}
    };
    const ExecutionInterval baseline[] = {{1,0,5}, {2,5,8}, {3,8,16}, {4,16,22}};
    check(example, 4, baseline, 4, 1);

    PCB single[] = {{.pid=7, .burst_time=3}};
    const ExecutionInterval one[] = {{7,0,3}};
    check(single, 1, one, 1, 0);

    PCB mixed[] = {
        {.pid=1, .arrival_time=9, .burst_time=2},
        {.pid=8, .arrival_time=2, .burst_time=1, .priority=-5},
        {.pid=3, .arrival_time=2, .burst_time=4, .priority=9}
    };
    const ExecutionInterval gaps[] = {
        {GANTT_IDLE_PID,0,2}, {3,2,6}, {8,6,7}, {GANTT_IDLE_PID,7,9}, {1,9,11}
    };
    check(mixed, 3, gaps, 5, 0);

    ExecutionInterval storage[5];
    for (size_t limit = 0; limit < 5; ++limit) {
        GanttChart chart = {.intervals = storage, .capacity = limit};
        reset_processes(mixed, 3);
        int result = fcfs(mixed, 3, &chart);
        CHECK(result == -1 && chart.count == limit);
        CHECK(mixed[0].completion_time == -1 && mixed[0].remaining_time == 2);
    }
    GanttChart chart = {.intervals = storage, .capacity = 5};
    single[0].arrival_time = INT_MAX - 2;
    reset_processes(single, 1);
    int result = fcfs(single, 1, &chart);
    CHECK(result == -1);
    puts("FCFS checks passed");
}
