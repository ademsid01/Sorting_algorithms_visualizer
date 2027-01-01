#ifndef VISUALIZER_H
#define VISUALIZER_H

#include "instrumentation.h"
#include <stddef.h>

void visualize_sort(const int *original, size_t size, ExecutionTrace *trace);

#endif