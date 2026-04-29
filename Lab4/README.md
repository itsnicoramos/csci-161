# Lab 4 Bug Report List

## Overview

Lab 4 introduces a new C++ application that manages bug reports using a custom doubly linked list class. The program stores each bug report with:

- a bug name
- a short description
- the name of the file suspected to contain the bug

The main executable, `lab4x`, lets the user work with two bug lists. While the program is running, the user can insert bugs, remove bugs, look up bugs by name, print reports, print bugs for a specific file, duplicate the first list into the second list, and switch between the active lists.

The main goal of the lab is to implement the `buglist` class correctly in `buglist.cpp` while following the interface and design already defined in `buglist.h`.

## Program Commands

The user is repeatedly shown this command menu:

- `H` : show the help menu
- `Q` : quit the program
- `P` : print all bugs in the current list
- `F` : print all bugs in the current list that belong to a specific file
- `I` : insert a new bug into the current list
- `L` : look up a bug by name in the current list
- `R` : remove a bug by name from the current list
- `D` : create the second bug list as a duplicate of the first list
- `S` : switch between the first and second lists

## Required Behavior

This lab differs from earlier linked list work in a few important ways:

- Bugs must always be kept in sorted order by bug name.
- Insertion must place the new bug directly into its correct sorted position.
- The list is never sorted afterward because it should already be sorted at all times.
- Removal is done by bug name, not just from the front of the list.
- Insert should fail if a bug with the same name and the same file already exists.

## Data Structure Design

The `buglist` class uses a doubly linked list. Each node stores:

- `name`
- `desc`
- `file`
- `next`
- `prev`

The list itself stores:

- `front` pointer
- `back` pointer
- `numBugs` count

The list should remain consistent after every operation. That means `front`, `back`, `next`, `prev`, and `numBugs` must all be updated correctly for empty lists, one-node lists, front insertions, back insertions, middle insertions, and removals from any position.

## Files in This Lab

- `lab4.cpp` and `lab4.h`: provided application logic and user interaction
- `buglist.h`: provided class definition and method specifications
- `buglist.cpp`: file where the `buglist` methods must be implemented
- `test4.h` and `test4.cpp`: files you may use for your own testing
- `makefile`: builds the main program and test program


## Methods to Implement

The `buglist` class is responsible for the linked list behavior. Key responsibilities include:

- creating and initializing bug nodes
- printing one bug in the required format
- printing all bugs in order
- printing only the bugs that match a specific file
- inserting a new bug in sorted order
- looking up a bug by name and returning its description and file
- removing a bug by name and freeing its memory
- creating a deep copy of another `buglist`
- destroying the entire list safely

Both `prtAll()` and `prtFile()` must use the provided `prtBug(...)` display logic for individual bug output.

## Implementation Expectations

- Use your own linked list logic.
- Do not use `std::vector`.
- Do not use special-purpose or third-party C++ libraries.
- Keep the design centered on pointers, nodes, and class methods.
- Make sure copying creates a deep copy, not shared nodes.
- Make sure the destructor frees all dynamically allocated memory.

The starter `buglist.cpp` file is incomplete, so the lab will not fully compile until the missing methods are added.

## Suggested Development Order

A practical order for building the lab is:

1. Add skeletal definitions for all missing methods so the file can compile.
2. Confirm the constructor and basic printing behavior work.
3. Implement helper functions such as node creation and lookup.
4. Implement insertion and verify the list structure stays valid.
5. Update insertion so it keeps the list sorted by bug name.
6. Implement lookup, file-based printing, and removal.
7. Finish the copy constructor and destructor.
8. Add tests in `test4.cpp` for edge cases.

## Build and Run

From the `Lab4` directory:

```bash
make
./lab4x
./test4x
make clean
```

The makefile builds:

- `lab4x` for the main interactive program
- `test4x` for custom testing

## Summary

Lab 4 is focused on implementing a class-based doubly linked list for bug reports. The most important parts are maintaining sorted insertion, handling removal by name correctly, preserving list integrity in all edge cases, and following the provided interface without adding unnecessary library dependencies.
