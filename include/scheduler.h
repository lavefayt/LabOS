#ifndef SCHEDULER_H
#define SCHEDULER_H

#include "process.h"
#include "gantt.h"

int fcfs(
    PCB processes[],
    size_t count,
    GanttChart *chart
);

int sjf(
    PCB processes[],
    size_t count,
    GanttChart *chart
);

int srtf(
    PCB processes[],
    size_t count,
    GanttChart *chart
);

#endif