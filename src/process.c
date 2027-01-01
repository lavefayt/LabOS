#define _POSIX_C_SOURCE 200809L
#include "process.h"

#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void reset_processes(PCB processes[], size_t count)
{
    for (size_t i = 0; i < count; ++i) {
        processes[i].remaining_time = processes[i].burst_time;
        processes[i].completion_time = -1;
        processes[i].waiting_time = 0;
        processes[i].turnaround_time = 0;
    }
}

static int parse_row(const char *line, PCB *p)
{
    // File order differs from the declaration order in process.h.
    int *fields[] = {&p->pid, &p->arrival_time, &p->burst_time, &p->priority};
    for (size_t i = 0; i < 4; ++i) {
        char *end;
        errno = 0;
        long value = strtol(line, &end, 10);
        if (end == line || errno == ERANGE || value < INT_MIN || value > INT_MAX)
            return -1;
        if (*end && !isspace((unsigned char)*end))
            return -1;
        *fields[i] = (int)value;
        line = end;
    }
    while (isspace((unsigned char)*line))
        ++line;
    return *line == '\0' ? 0 : -1;
}

int read_processes(const char *filename, PCB **processes, size_t *count)
{
    if (processes)
        *processes = NULL;
    if (count)
        *count = 0;
    if (!filename || !processes || !count)
        return -1;

    FILE *file = fopen(filename, "r");
    if (!file) {
        perror(filename);
        return -1;
    }

    PCB *rows = NULL;
    size_t used = 0, capacity = 0;
    char *line = NULL;
    size_t line_size = 0;
    ssize_t length;
    int latest = 0, total = 0;
    const char *error = NULL;

    while ((length = getline(&line, &line_size, file)) >= 0) {
        PCB p = {0};
        if (memchr(line, '\0', (size_t)length) || parse_row(line, &p) != 0) {
            error = "expected four integers (PID AT BT PRIORITY)";
            break;
        }
        if (p.pid <= 0 || p.arrival_time < 0 || p.burst_time <= 0) {
            error = "require PID > 0, AT >= 0 and BT > 0";
            break;
        }
        for (size_t i = 0; i < used; ++i) {
            if (rows[i].pid == p.pid) {
                error = "duplicate PID";
                break;
            }
        }
        if (error)
            break;

        if (p.arrival_time > latest)
            latest = p.arrival_time;
        // Check latest + total + burst before doing any addition.
        if (p.burst_time > INT_MAX - latest - total) {
            error = "simulation time exceeds int range";
            break;
        }
        total += p.burst_time;

        if (used == capacity) {
            if (capacity > SIZE_MAX / sizeof(PCB) / 2) {
                error = "process array too large";
                break;
            }
            capacity = capacity ? capacity * 2 : 8;
            PCB *grown = realloc(rows, capacity * sizeof(PCB));
            if (!grown) {
                error = "cannot allocate process array";
                break;
            }
            rows = grown;
        }
        rows[used++] = p;
    }

    free(line);
    if (!error && (ferror(file) || !feof(file)))
        error = "cannot read input";
    if (fclose(file) != 0 && !error)
        error = "cannot close input";
    if (!error && !used)
        error = "empty input";
    if (error) {
        fprintf(stderr, "%s:%zu: %s\n", filename, used + 1, error);
        free(rows);
        return -1;
    }

    reset_processes(rows, used);
    *processes = rows;
    *count = used;
    return 0;
}
