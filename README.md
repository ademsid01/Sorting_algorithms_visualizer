
# Sorting Algorithm Visualizer

A C project that implements sorting algorithms, generates different datasets, tracks sorting operations, and visualizes the sorting process in the terminal.

## Features

- Bubble Sort
- Selection Sort
- Insertion Sort
- Merge Sort
- Dataset generation:
  - Random
  - Ascending
  - Descending
  - Nearly sorted
  - High duplicates
- Sorting instrumentation:
  - Comparisons
  - Swaps
  - Assignments
  - Number of recorded steps
- Interactive terminal visualization:
  - Pause and resume
  - Single-step playback
  - Adjustable animation delay

## Requirements

- GCC compiler
- Make
- Linux or WSL terminal

## Compilation

Clone the repository, enter its directory, and run:

```bash
make
```

## Execution

```bash
./sorting
```

## Project Structure

```text
sorting_project/
├── include/
│   ├── algorithms.h
│   ├── dataset.h
│   ├── duel.h
│   ├── instrumentation.h
│   ├── menu.h
│   └── visualizer.h
├── src/
│   ├── algorithms.c
│   ├── dataset.c
│   ├── duel.c
│   ├── instrumentation.c
│   ├── main.c
│   ├── menu.c
│   └── visualizer.c
├── Makefile
└── README.md
```

## Project Status

Under development.
