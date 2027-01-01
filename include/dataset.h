#ifndef DATASET_H
#define DATASET_H
#include "instrumentation.h"
void generate_random(InstrumentedArray *arr,int min , int max);
void generate_ascending(InstrumentedArray *arr);
void generate_descending(InstrumentedArray *arr);
void generate_nearly_sorted(InstrumentedArray *arr);
void generate_duplicate(InstrumentedArray *arr);
#endif