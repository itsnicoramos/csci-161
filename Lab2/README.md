# Lab 2 Item Ranking Program

## Overview
This program manages a ranking list stored in a text file.
Each line in the file has:
- a positive integer rank
- a description

Example:
```txt
1500 Pizza
1400 Burger
```

The program:
1. Reads all valid lines from the file into a dynamic array of `ItemRank`.
2. Starts with capacity 10 and doubles capacity when full.
3. Runs one head-to-head matchup (you choose first, second, or draw).
4. Updates both item ranks using `calcNewRank()`.
5. Sorts items from lowest to highest rank using recursive quicksort and a separate partition function.
6. Writes the updated sorted rankings back to the same file.

## Core Requirements Met
- Dynamic array allocation with manual resizing (no `vector`)
- Manual deallocation with `delete[]`
- Recursive quicksort with separate partition function
- Rank updates from matchup outcome
- File read and file write for rankings

## Build and Run
From the `Lab2` folder:

```bash
make
./lab2x <rankings_file>
```

Run tests:

```bash
./test2x
```

Clean build files:

```bash
make clean
```

## Files
- `lab2.cpp`: main program flow and user interaction
- `lab2.h`: declarations for main helpers
- `ranking.h`: `ItemRank` struct and ranking function declarations
- `ranking.cpp`: rank logic, resizing, quicksort/partition, file I/O
- `test2.cpp`: test runner for functions
- `test2.h`: test function declarations
- `makefile`: build targets for `lab2x` and `test2x`
