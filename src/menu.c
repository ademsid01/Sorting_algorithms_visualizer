#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#include "menu.h"
#include "algorithms.h"
#include "instrumentation.h"
#include "dataset.h"
#include "visualizer.h"

void sorting_menu(InstrumentedArray *arr) {

    char sorttype[20];
    char answer;

    int *original = malloc(arr->size * sizeof(int));

    if (original == NULL) {
        printf("Memory allocation failed.\n");
        return;
    }

    for (size_t i = 0; i < arr->size; i++) {
        original[i] = arr->data[i];
    }

    while (1) {

        printf("\nWould you like to sort your array? (Y/N)\n");
        scanf(" %c", &answer);

        if (answer == 'N' || answer == 'n') {
            break;
        }

        if (answer != 'Y' && answer != 'y') {
            printf("Invalid answer.\n");
            continue;
        }

        for (size_t i = 0; i < arr->size; i++) {
            arr->data[i] = original[i];
        }

        arr->metrices.comparisons = 0;
        arr->metrices.swaps = 0;
        arr->metrices.assignments = 0;
        arr->metrices.step_count = 0;

        printf("\nChoose sorting algorithm:\n");
        printf("1. Bubble sort\n");
        printf("2. Selection sort\n");
        printf("3. Insertion sort\n");
        printf("4. Merge sort\n");

        if (scanf(" %19s", sorttype) != 1) {
            break;
        }

        for (size_t i = 0; sorttype[i] != '\0'; i++) {
            sorttype[i] = tolower((unsigned char)sorttype[i]);
        }

        ExecutionTrace trace;

        if (!init_trace(&trace, 10000)) {
            printf("Trace allocation failed.\n");
            break;
        }

        if (strcmp(sorttype, "1") == 0 || strcmp(sorttype, "bubblesort") == 0) {
            bubble_sort(arr, &trace);
        }
        else if (strcmp(sorttype, "2") == 0 || strcmp(sorttype, "selectionsort") == 0) {
            selection_sort(arr, &trace);
        }
        else if (strcmp(sorttype, "3") == 0 || strcmp(sorttype, "insertionsort") == 0) {
            insertion_sort(arr, &trace);
        }
        else if (strcmp(sorttype, "4") == 0 || strcmp(sorttype, "mergesort") == 0) {
            merge_sort(arr, &trace, arr->size);
        }
        else {
            printf("Invalid sorting algorithm.\n");
            free_trace(&trace);
            continue;
        }

        printf("\nSorted array:\n");

        for (size_t i = 0; i < arr->size; i++) {
            printf("%d ", arr->data[i]);
        }

        printf("\nComparisons: %llu\n", arr->metrices.comparisons);
        printf("Swaps: %llu\n", arr->metrices.swaps);
        printf("Assignments: %llu\n", arr->metrices.assignments);
        printf("Recorded steps: %zu\n", trace.count);

        visualize_sort(original, arr->size, &trace);
        free_trace(&trace);
    }

    free(original);
}

void dataset_menu() {
    InstrumentedArray dataset;
    int choice;

    if (!init_array(&dataset, 100)) {
        printf("Memory allocation failed.\n");
        return;
    }
    printf("Dataset size: %zu\n", dataset.size);

    while (1) {
        printf("\nChoose the type of array:\n");
        printf("1. Random\n");
        printf("2. Ascending\n");
        printf("3. Descending\n");
        printf("4. Nearly sorted\n");
        printf("5. High duplicates\n");
        printf("0. Exit\n");
        printf("Your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input.\n");
            free(dataset.data);
            return;
        }

        switch (choice) {
            case 1:
                generate_random(&dataset, 1, 100);
                break;
            case 2:
                generate_ascending(&dataset);
                break;
            case 3:
                generate_descending(&dataset);
                break;
            case 4:
                generate_nearly_sorted(&dataset);
                break;
            case 5:
                generate_duplicate(&dataset);
                break;
            case 0:
                free(dataset.data);
                return;
            default:
                printf("Invalid choice.\n");
                continue;
        }

        printf("Generated array: ");
        for (size_t i = 0; i < dataset.size; i++) {
            printf("%d ", dataset.data[i]);
        }
        printf("\n");
        sorting_menu(&dataset);
    }
}