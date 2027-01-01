#define _DEFAULT_SOURCE

#include "visualizer.h"

#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <unistd.h>
#include <sys/select.h>
#include <stdint.h>

#define MIN_DELAY 1
#define MAX_DELAY 500
#define DEFAULT_DELAY 20
#define DELAY_CHANGE 10

static void print_array(const int *data, size_t size,
                        const SortStep *step, int show_step) {

    for (size_t i = 0; i < size; i++) {

        int highlighted = 0;

        if (show_step) {
            if (step->type == OP_COMPARE || step->type == OP_SWAP) {
                highlighted = (i == step->idx1 ||
                    (step->idx2 != SIZE_MAX && i == step->idx2));
            } else {
                highlighted = (i == step->idx1);
            }
        }

        if (highlighted) {
            printf("[%d] ", data[i]);
        } else {
            printf("%d ", data[i]);
        }
    }

    printf("\n");
}

static void apply_step(int *data, const SortStep *step) {

    switch (step->type) {

        case OP_COMPARE:
            break;

        case OP_SWAP: {
            int temp = data[step->idx1];
            data[step->idx1] = data[step->idx2];
            data[step->idx2] = temp;
            break;
        }

        case OP_ASSIGN:
            data[step->idx1] = step->value;
            break;

        case OP_MARK_SORTED:
            break;
    }
}

static void display_step(const int *data, size_t size,
                         const SortStep *step, size_t current,
                         size_t total, int delay) {

    printf("\033[2J\033[H");

    printf("SORTING VISUALIZER\n");
    printf("------------------\n");

    printf("Step: %zu / %zu\n", current, total);
    printf("Delay: %d ms\n\n", delay);

    switch (step->type) {

        case OP_COMPARE:
            if (step->idx2 == SIZE_MAX) {
                printf("Comparing %d with key %d\n",
                       data[step->idx1], step->value);
            } else {
                printf("Comparing positions %zu and %zu\n",
                       step->idx1, step->idx2);
            }
            break;

        case OP_SWAP:
            printf("Swapping positions %zu and %zu\n",
                   step->idx1, step->idx2);
            break;

        case OP_ASSIGN:
            printf("Assigning %d to position %zu\n",
                   step->value, step->idx1);
            break;

        case OP_MARK_SORTED:
            printf("Position %zu is sorted\n", step->idx1);
            break;
    }

    printf("\nArray:\n");
    print_array(data, size, step, 1);

    printf("\nControls: P = pause/resume | N = next step");
    printf(" | +/- = delay | Q = quit\n");

    fflush(stdout);
}

static int read_key(int wait_ms) {

    fd_set input;
    FD_ZERO(&input);
    FD_SET(STDIN_FILENO, &input);

    struct timeval timeout;
    struct timeval *timeout_ptr = NULL;

    if (wait_ms >= 0) {
        timeout.tv_sec = wait_ms / 1000;
        timeout.tv_usec = (wait_ms % 1000) * 1000;
        timeout_ptr = &timeout;
    }

    int result = select(STDIN_FILENO + 1, &input, NULL,
                        NULL, timeout_ptr);

    if (result <= 0) {
        return -1;
    }

    char key;

    if (read(STDIN_FILENO, &key, 1) != 1) {
        return -1;
    }

    return key;
}

void visualize_sort(const int *original, size_t size,
                    ExecutionTrace *trace) {

    if (original == NULL || trace == NULL || trace->steps == NULL) {
        printf("Invalid visualizer input.\n");
        return;
    }

    int *visual_data = malloc(size * sizeof(int));

    if (visual_data == NULL) {
        printf("Visualizer memory allocation failed.\n");
        return;
    }

    for (size_t i = 0; i < size; i++) {
        visual_data[i] = original[i];
    }

    struct termios old_terminal, new_terminal;

    if (tcgetattr(STDIN_FILENO, &old_terminal) == -1) {
        printf("Visualizer requires an interactive terminal.\n");
        free(visual_data);
        return;
    }

    new_terminal = old_terminal;
    new_terminal.c_lflag &= ~(ICANON | ECHO);
    new_terminal.c_cc[VMIN] = 1;
    new_terminal.c_cc[VTIME] = 0;

    if (tcsetattr(STDIN_FILENO, TCSANOW, &new_terminal) == -1) {
        printf("Could not enable keyboard controls.\n");
        free(visual_data);
        return;
    }

    int delay = DEFAULT_DELAY;
    int paused = 0;
    int quit = 0;

    size_t cursor = 0;
    trace->playback_cursor = 0;

    printf("\033[2J\033[H");
    printf("SORTING VISUALIZER\n");
    printf("------------------\n");
    printf("Original array:\n");
    print_array(visual_data, size, NULL, 0);
    printf("\nPress any key to start playback...\n");
    fflush(stdout);

    read_key(-1);

    while (cursor < trace->count && !quit) {

        int key = read_key(paused ? -1 : delay);

        if (key == 'q' || key == 'Q') {
            quit = 1;
            break;
        }

        if (key == 'p' || key == 'P') {
            paused = !paused;
            continue;
        }

        if (key == '+' || key == '=') {
            if (delay < MAX_DELAY) {
                delay += DELAY_CHANGE;
                if (delay > MAX_DELAY) {
                    delay = MAX_DELAY;
                }
            }
            continue;
        }

        if (key == '-') {
            if (delay > MIN_DELAY) {
                delay -= DELAY_CHANGE;
                if (delay < MIN_DELAY) {
                    delay = MIN_DELAY;
                }
            }
            continue;
        }

        if (paused && key != 'n' && key != 'N') {
            continue;
        }

        if (key == 'n' || key == 'N') {
            paused = 1;
        }

        apply_step(visual_data, &trace->steps[cursor]);

        cursor++;
        trace->playback_cursor = cursor;

        display_step(visual_data, size,
                     &trace->steps[cursor - 1],
                     cursor, trace->count, delay);
    }

    tcsetattr(STDIN_FILENO, TCSANOW, &old_terminal);

    printf("\n");

    if (quit) {
        printf("Playback stopped by user.\n");
    } else {
        printf("Sorting visualization completed!\n");
    }

    printf("Final array:\n");
    print_array(visual_data, size, NULL, 0);

    free(visual_data);
}