#ifndef GANTT_H
#define GANTT_H

#include <stddef.h>

#define GANTT_IDLE_PID (-1)

typedef struct {
    int pid;
    int start_time;
    int end_time;
} ExecutionInterval;

typedef struct {
    ExecutionInterval *intervals;
    size_t count;
    size_t capacity;
} GanttChart;

void gantt_init(GanttChart *chart);

int gantt_add(
    GanttChart *chart,
    int pid,
    int start_time,
    int end_time
);

void gantt_print(const GanttChart *chart);

void gantt_free(GanttChart *chart);

#endif