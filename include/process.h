#ifndef PROCESS_H
#define PROCESS_H

#include <stddef.h>

typedef struct {
    int pid;
    int arrival_time;
    int priority;
    int burst_time;
    int completion_time;
    int turnaround_time;
    int waiting_time;
    int remaining_time;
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