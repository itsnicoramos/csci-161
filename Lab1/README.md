# Lab 1 Item Ranking Program

## Overview
This C++ program manages a ranked list of items stored in a text file.
Each line in the file is expected to contain:
- a positive integer rank
- a text description

The program reads the file, runs one head to head comparison between two randomly chosen items, updates both ranks, and writes the updated data back to the same file.

## Main Behavior
1. Prompt for a rankings filename.
2. Validate the filename is not empty.
3. Read rankings into a fixed-size array (`MaxItems = 50`).
4. Validate each input line:
- rank must be numeric and greater than 0
- description must contain at least one non-whitespace character
5. Randomly pick two distinct items and ask the user:
- `F` for first
- `S` for second
- `D` for draw
6. Update ranks using the Elo-style `calcNewRank()` function.
7. Write updated rankings back to the same file.

## Project Files
- `lab1.cpp`: main flow, welcome message, and filename checks
- `lab1.h`: declarations for main helpers and `MaxItems`
- `ranking.cpp`: file parsing, matchup flow, rank calculations, and file writing
- `ranking.h`: `ItemRank` struct and ranking function declarations
- `test1.cpp`: function test driver
- `test1.h`: test declarations
- `makefile`: build rules for app and tests

## Build
From the `Lab1` folder:

```bash
make all
```

This builds:
- `lab1x` (main program)
- `test1x` (test program)

## Run
Main program:

```bash
./lab1x
```

Test program:

```bash
./test1x
```

## Input File Format Example
```txt
1500 Pizza
1420 Tacos
1600 Sushi
```

Descriptions may include spaces. The program splits the first token as rank and treats the remainder of the line as description.
