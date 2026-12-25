#ifndef PROCESS_H
#define PROCESS_H

#include <stddef.h>

typedef struct {
    int pid;
    int arrival_time;
    int burst_time;
    int priority;

    int remaining_time;
    int completion_time;
    int waiting_time;
    int turnaround_time;
} PCB;

int read_processes(
    const char *filename,
    PCB **processes,
    size_t *count
);

void reset_processes(
    PCB processes[],
    size_t count
);

#endif