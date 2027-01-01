#ifndef INSTRUMENTATION_H
#define INSTRUMENTATION_H
#include <stdbool.h>
#include <stddef.h>
typedef struct {
    unsigned long long comparisons ;
    unsigned long long swaps ; 
    unsigned long long assignments ; 
    unsigned long long step_count ; 
    double elapsed_time_ms ; 
} SortMetrices ;
typedef struct {
    int *data ;
    size_t size ; 
    size_t capacity ; 
    SortMetrices metrices ;
} InstrumentedArray;
typedef enum {
    OP_COMPARE ,
    OP_SWAP ,
    OP_ASSIGN ,
    OP_MARK_SORTED ,
} OperationType ;
typedef struct {
    OperationType type ;
    size_t idx1 ;
    size_t idx2 ;
    int value ;
}SortStep;
typedef struct {
    SortStep *steps ;
    size_t count ; 
    size_t capacity ; 
    size_t playback_cursor ;
}ExecutionTrace;


bool init_array(InstrumentedArray *arr , size_t size);
bool compare_elements(InstrumentedArray *arr , ExecutionTrace *trace , size_t i , size_t j);
void swap_elements(InstrumentedArray *arr ,ExecutionTrace *trace, size_t i , size_t j);
bool compare_key(InstrumentedArray *arr,ExecutionTrace *trace, size_t i, int key);
bool compare_merge_elements(InstrumentedArray *arr,ExecutionTrace *trace,int a, int b,size_t i, size_t j
);
void assign_elements(InstrumentedArray *arr ,ExecutionTrace *trace , size_t i , int value);
bool init_trace(ExecutionTrace *trace , size_t capacity);
void free_trace(ExecutionTrace *trace);
bool record_step(ExecutionTrace *trace , OperationType type , size_t idx1, size_t idx2 , int value);
#endif