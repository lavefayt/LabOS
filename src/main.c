#include "metrics.h"
#include "scheduler.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef int (*Scheduler)(PCB *, size_t, GanttChart *);

static Scheduler select_scheduler(const char *name)
{
    if (strcmp(name, "fcfs") == 0)
        return fcfs;
    if (strcmp(name, "sjf") == 0)
        return sjf;
    if (strcmp(name, "srtf") == 0)
        return srtf;
    return NULL;
}

int main(int argc, char *argv[])
{
    Scheduler schedule = argc == 3 ? select_scheduler(argv[1]) : NULL;
    if (!schedule) {
        fprintf(stderr, "Usage: ./labos {fcfs|sjf|srtf} <process-file>\n");
        return EXIT_FAILURE;
    }

    PCB *processes = NULL;
    size_t count = 0;
    // read_processes also resets the simulation fields for this run.
    if (read_processes(argv[2], &processes, &count) != 0)
        return EXIT_FAILURE;

    GanttChart chart;
    gantt_init(&chart);
    int status = EXIT_FAILURE;
    if (schedule(processes, count, &chart) != 0) {
        fprintf(stderr, "%s scheduling failed\n", argv[1]);
    } else {
        calculate_metrics(processes, count);
        print_metrics(processes, count);
        gantt_print(&chart);
        if (fflush(stdout) == EOF || ferror(stdout))
            fprintf(stderr, "Failed to write results\n");
        else
            status = EXIT_SUCCESS;
    }

    gantt_free(&chart);
    free(processes);
    return status;
}
