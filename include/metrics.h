#ifndef METRICS_H
#define METRICS_H

#include "process.h"

void calculate_metrics(
    PCB processes[],
    size_t count
);

void print_metrics(
    const PCB processes[],
    size_t count
);

#endif