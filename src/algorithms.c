#include "algorithms.h"
#include "instrumentation.h"
#include <stdio.h>
#include <stdlib.h>

void bubble_sort(InstrumentedArray *arr, ExecutionTrace *trace) {
    size_t i, j;

    if (arr->size < 2) return;

    for (i = 0; i < arr->size - 1; i++) {
        for (j = 0; j < arr->size - i - 1; j++) {
            if (compare_elements(arr, trace, j, j + 1)) {
                swap_elements(arr, trace, j, j + 1);
            }
        }
    }
}

void selection_sort(InstrumentedArray *arr, ExecutionTrace *trace) {
    size_t i, j;
    size_t min_index;

    if (arr->size < 2) return;

    for (i = 0; i < arr->size - 1; i++) {
        min_index = i;

        for (j = i + 1; j < arr->size; j++) {
            if (compare_elements(arr, trace, min_index, j)) {
                min_index = j;
            }
        }

        if (min_index != i) {
            swap_elements(arr, trace, i, min_index);
        }
    }
}

void insertion_sort(InstrumentedArray *arr, ExecutionTrace *trace) {
    size_t i, j;
    int key;

    for (i = 1; i < arr->size; i++) {
        key = arr->data[i];
        j = i;

        while (j>0 && compare_key(arr,trace,j-1,key)) {
            assign_elements(arr, trace, j, arr->data[j - 1]);
            j--;
        }

        assign_elements(arr, trace, j, key);
    }
}

static void merge(InstrumentedArray *arr, ExecutionTrace *trace, int *temp,size_t left, size_t mid, size_t right) {
    size_t i = left, j = mid, k = left;

    for (size_t n = left; n < right; n++) {
        temp[n] = arr->data[n];
    }

    while (i < mid && j < right) {
        if (compare_merge_elements(arr, trace, temp[i], temp[j], i, j)) {
            assign_elements(arr, trace, k++, temp[i++]);
        } else {
            assign_elements(arr, trace, k++, temp[j++]);
        }
    }
    while (i < mid) {
        assign_elements(arr, trace, k++, temp[i++]);
    }
    while (j < right) {
        assign_elements(arr, trace, k++, temp[j++]);
    }
}

static void merge_range(InstrumentedArray *arr, ExecutionTrace *trace, int *temp,size_t left, size_t right) {
    if (right - left <= 1) {
        return;
    }
    size_t mid = left + (right - left) / 2;
    merge_range(arr, trace, temp, left, mid);
    merge_range(arr, trace, temp, mid, right);
    merge(arr, trace, temp, left, mid, right);
}

void merge_sort(InstrumentedArray *arr, ExecutionTrace *trace, size_t size) {
    if (size <= 1) {
        return;
    }
    int *temp = malloc(size * sizeof(int));
    if (temp == NULL) {
        printf("Memory allocation failed .\n");
        return;
    }
    merge_range(arr, trace, temp, 0, size);
    free(temp);
}