#ifndef ALGORITHMS_H
#define ALGORITHMS_H
#include "instrumentation.h"
void bubble_sort(InstrumentedArray *arr , ExecutionTrace *trace);
void selection_sort(InstrumentedArray *arr , ExecutionTrace *trace);
void insertion_sort(InstrumentedArray *arr , ExecutionTrace *trace);
void merge_sort(InstrumentedArray *arr , ExecutionTrace *trace , size_t size);
#endif