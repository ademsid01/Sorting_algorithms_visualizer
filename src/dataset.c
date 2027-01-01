#include "dataset.h"
#include "instrumentation.h"
#include <stdlib.h>

void generate_random(InstrumentedArray *arr,int min , int max) {
    for(size_t i = 0 ; i<arr->size ; i++) {
        arr->data[i] = rand()%(max-min+1)+min ;
    }
}
void generate_ascending(InstrumentedArray *arr) {
    for (size_t i= 0 ; i <arr->size ; i++) {
        arr->data[i] = i +1;
    }
}
void generate_descending(InstrumentedArray *arr) {
    for (size_t i =  0 ; i<arr->size ; i++) {
        arr->data[i] = (arr->size - i) ;
    }
}
void generate_nearly_sorted(InstrumentedArray *arr) {
    generate_ascending(arr) ;
        size_t swaps = arr->size * 5 /100 ;
        for(size_t i = 0 ; i <swaps ; i++) {
            size_t a  = rand() % arr->size ; 
            size_t b = rand() % arr->size ;
            while(b==a) {
                b = rand() %arr->size ; 
            }
            int temp = arr->data[a];
            arr->data[a] = arr->data[b];
            arr->data[b] = temp;
        }
    }

void generate_duplicate(InstrumentedArray *arr) {
    if(arr->size==0) {
        return ;
    }
    int common = 7 ;
    size_t duplicates  = arr->size *3 /4 ;
    for (size_t i = 0 ; i <duplicates  ; i++) {
        arr->data[i] = common ;
    }
    for (size_t i = 0 ; i <arr->size ; i++) {
        size_t j = rand() %arr->size ; 
        int temp = arr->data[i] ;
        arr->data[i] =arr->data[j] ;
        arr->data[j] = temp ;
    }
}