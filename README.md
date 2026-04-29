# CSCI 161 Computer Science II Labs

Live showcase: https://itsnicoramos.github.io/csci-161/

This repository contains a sequence of C++ lab projects completed for CSCI 161. The work progresses from file-based programs and fixed arrays to custom dynamic arrays, linked lists, class-based abstractions, and binary search trees.

The code is intentionally written around core language features and hand-built data structures rather than STL containers. As a result, the repository is a compact record of pointer work, recursive algorithms, object-oriented design, and command-line program structure.

## For Visitors

If you are opening this repository for the first time, the easiest way to browse it is:

1. Start with the lab summary below.
2. Open the `README.md` inside the lab folder you care about.
3. Build that lab from its own directory with `make`.

Each lab is self-contained, with its own source files, headers, test driver, and build script.

## Repository Map

- `Lab1`: fixed-size array processing and file I/O
- `Lab2`: dynamic arrays, resizing, and recursive quicksort
- `Lab3`: doubly linked lists and recursive merge sort
- `Lab4`: class-based bug tracking with a sorted doubly linked list
- `lab5`: class-based bug tracking with a binary search tree
- `Bonus lab`: an extension of `lab5` that adds tree removal and deep-copy assignment

Together, these folders show a steady shift from procedural code toward reusable data-structure classes.

## Lab Sequence

### Lab 1: Item Ranking Program

Lab 1 is a file-driven ranking program. It reads items from disk, selects a matchup, updates scores using an Elo-style calculation, and writes the results back to the rankings file.

Main concepts:

- fixed-capacity arrays
- file parsing and output
- basic decomposition across multiple source files
- simple user interaction

### Lab 2: Dynamic Ranking System

Lab 2 replaces the fixed-size array with a manually managed dynamic array. The program grows storage as needed and sorts the results with a recursive quicksort.

Main concepts:

- `new[]` and `delete[]`
- manual resizing and copying
- recursive quicksort
- separating ranking logic from interface code

### Lab 3: Linked List Ranking System

Lab 3 moves the ranking system onto a custom doubly linked list and performs sorting with a recursive merge sort over linked nodes.

Main concepts:

- doubly linked list structure
- pointer-based insertion and removal
- recursive merge sort on a custom list
- complete deallocation of dynamic memory

### Lab 4: Bug Report List

Lab 4 changes the problem domain from ranking items to tracking software bugs. The central type is a `buglist` class backed by a sorted doubly linked list.

Main concepts:

- class design and encapsulation
- sorted insertion into a linked structure
- lookup, removal, filtering, and duplication
- copy control and destructor behavior

### Lab 5: Bug Report Tree

Lab 5 replaces the linked list with a binary search tree. The `bugtree` class stores bug reports by name and supports lookup and ordered traversal through recursive tree operations.

Main concepts:

- binary search tree recursion
- recursive insertion, lookup, traversal, and cleanup
- unique-key enforcement
- testing through a derived debug class

### Bonus Lab: Bug Tree Enhancements

The bonus lab extends the Lab 5 tree implementation with deletion and deep-copy assignment. It also adds an interactive two-tree workflow so removal and copying can be exercised directly from the command line.

Main concepts:

- BST deletion across leaf, one-child, and two-child cases
- subtree minimum and maximum helpers
- pre-order tree copying
- overloaded assignment for deep copies

## What This Repository Demonstrates

Across the full set of labs, the repository demonstrates:

- command-line C++ programs
- file input and output
- fixed arrays and dynamic arrays
- manual memory management
- recursive quicksort and merge sort
- linked lists and binary search trees
- class-based program organization
- test drivers for structural validation

## Build Notes

Build each lab from inside its own folder. Example:

```bash
cd Lab4
make
./lab4x
```

The executable name changes by lab, so use the target defined in that lab's `makefile`.

Some folder names use spaces, so quoting paths is a good habit when using `cd` in the terminal.

## Why It Matters

This repository is both coursework and a small systems-programming portfolio. The projects are simple by design, but they make the mechanics of C++ explicit: allocation, ownership, pointer updates, recursion, and interface boundaries are all visible in the code instead of hidden behind library abstractions.
