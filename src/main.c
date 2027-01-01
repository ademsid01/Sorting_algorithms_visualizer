#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "instrumentation.h"
#include "menu.h"

int main() {

    InstrumentedArray arr;
    size_t size;

    srand(time(NULL));

    printf("Enter the size of your array: ");
    scanf("%zu", &size); 
    if ( size == 0) {
        printf("Invalid array size.\n");
        return 1;
    }

    if (!init_array(&arr, size)) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    for (size_t i = 0; i < size; i++) {
        printf("Enter element number %zu: ", i + 1);

        if (scanf("%d", &arr.data[i]) != 1) {
            printf("Invalid input.\n");
            free(arr.data);
            return 1;
        }
    }

    sorting_menu(&arr);

    dataset_menu();

    free(arr.data);

    return 0;
}