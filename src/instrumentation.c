#include "instrumentation.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
bool init_array (InstrumentedArray *arr , size_t size) {
    if(size==0) {
        return false ;
    }
    arr->data = malloc(size*sizeof(int));
    if (arr->data==NULL) {
        return false ; 
    }
    arr->size = size;
    arr->capacity = size ;

    arr->metrices.comparisons = 0;
    arr->metrices.swaps = 0;
    arr->metrices.assignments = 0;
    arr->metrices.step_count = 0;
    arr->metrices.elapsed_time_ms = 0.0;

    return true ; 
}
bool compare_elements(InstrumentedArray *arr ,ExecutionTrace *trace , size_t i , size_t j) {
    arr->metrices.comparisons++;
    arr->metrices.step_count++;
    record_step(trace , OP_COMPARE,i,j,0);
    return arr->data[i] >arr->data[j];
}
bool compare_key(InstrumentedArray *arr,ExecutionTrace *trace, size_t i, int key) {
    arr->metrices.comparisons++;
    arr->metrices.step_count++;
    record_step(trace, OP_COMPARE, i, SIZE_MAX, key);
    return arr->data[i] > key;
}
bool compare_merge_elements(InstrumentedArray *arr,ExecutionTrace *trace,int a, int b,size_t i, size_t j
) {
    arr->metrices.comparisons++;
    arr->metrices.step_count++;
    record_step(trace, OP_COMPARE, i, j, 0);
    return a <= b;
}
void swap_elements (InstrumentedArray *arr ,ExecutionTrace *trace, size_t i , size_t j) {
    int temp = arr->data[i];
    arr->data[i] = arr->data[j];
    arr->data[j] = temp;
    arr->metrices.swaps++;
    arr->metrices.step_count++;
    record_step(trace,OP_SWAP,i,j,0);
}
void assign_elements(InstrumentedArray *arr ,ExecutionTrace *trace , size_t i ,int value) {
    arr->data[i] = value;
    arr->metrices.assignments++;
    arr->metrices.step_count++;
    record_step(trace , OP_ASSIGN , i , 0 ,value);
}
bool init_trace(ExecutionTrace *trace , size_t capacity) {
    trace->steps = malloc(capacity *sizeof(SortStep));
    if (trace->steps==NULL) {
        return false ; 
    }
    trace->count = 0 ;
    trace->capacity = capacity ;
    trace->playback_cursor = 0;
    return true ; 
}
void free_trace(ExecutionTrace *trace) {
    free(trace->steps) ;
    trace->steps = NULL ;
    trace ->count = 0;
    trace->capacity = 0;
    trace->playback_cursor = 0;
}
bool record_step(ExecutionTrace *trace , OperationType type , size_t idx1, size_t idx2 , int value) {
    if(trace->count>=trace->capacity) {
        size_t new_capacity = trace->capacity == 0 ? 1 : trace->capacity * 2;

        SortStep *temp = realloc(trace->steps,new_capacity * sizeof(SortStep));
        if(temp==NULL) {
            printf("The capacity of the step recorder is full and allocating memory for new space failed .\n");
            return false ;
        }
        trace->steps=temp ;
        trace->capacity = new_capacity ;
    }
    trace->steps[trace->count].type = type ;
    trace->steps[trace->count].idx1 = idx1 ;
    trace->steps[trace->count].idx2 = idx2 ;
    trace->steps[trace->count].value = value ;
    trace->count++;
    return true ;
}