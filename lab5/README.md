# Lab 5 Bug Tree Architecture

## Overview

This lab is organized around a command-line bug tracker implemented with a custom binary search tree. Each bug report stores three pieces of information:

- `name`: a one-word identifier for the bug
- `desc`: a one-line description of the issue
- `file`: the source file associated with the bug

The program is split into a small interactive front end and a tree-based storage class. The front end collects user input and dispatches commands, while the `bugtree` class owns the data structure, preserves ordering, and provides the core operations used by both the main program and the test harness.

## Architectural Structure

### 1. User Interface Layer

The interactive interface is defined in `lab5.cpp` and `lab5.h`.

- `main()` creates a single `bugtree` object and runs the command loop.
- `help()` prints the available commands.
- `getCommand()` validates user input and normalizes commands to uppercase.
- `processCmd(...)` acts as the controller for the application. It translates each command into a call on the `bugtree` object.

This layer does not manage pointers or tree structure directly. Its responsibility is limited to:

- reading input from the user
- formatting prompts and basic messages
- passing requests to the tree implementation
- printing the results returned by the tree

That separation keeps the tree logic independent from the console interface.

### 2. Core Data Structure Layer

The storage engine is the `bugtree` class in `bugtree.h` and `bugtree.cpp`.

At the center of the design is the protected `bug` node structure. Each node contains:

- `name`
- `desc`
- `file`
- `left`
- `right`

The tree is intended to remain sorted by bug name according to binary search tree rules:

- every node in the left subtree has a name smaller than the current node
- every node in the right subtree has a name greater than or equal to the current node

The class maintains two key pieces of state:

- `root`, which points to the first node in the tree
- `numBugs`, which tracks how many bug records are currently stored

This design gives the program a clear ownership model: the `bugtree` object owns the entire tree, and individual nodes are created and destroyed only through class methods.

### 3. Public Interface vs. Internal Helpers

The class is organized into a public interface supported by protected helper functions.

Public methods:

- `prtAll()` prints every bug in sorted order
- `prtFile(string file)` prints only bugs associated with a given file
- `prtBug(...)` formats a single bug record
- `insert(...)` adds a new bug while preserving tree rules
- `lookup(...)` searches for a bug by name and returns its description and file

Protected helper methods:

- `create(...)` allocates and initializes a node
- `getByName(...)` performs a BST-guided search
- `deallocate(...)` recursively frees a subtree
- `printBugs(...)` performs the in-order traversal used by the print operations
- `insert(..., bug*& b)` performs recursive insertion inside a subtree

This split is important architecturally because the public methods provide a simple API to the rest of the program, while the protected helpers contain the recursive tree mechanics.

## Control Flow

The runtime flow is straightforward:

1. `main()` constructs an empty `bugtree`.
2. The program prints the help menu.
3. The user enters a command.
4. `processCmd(...)` interprets the command.
5. The request is delegated to the tree through methods such as `insert`, `lookup`, `prtAll`, or `prtFile`.
6. Output is displayed to the console.
7. When the user quits, the `bugtree` destructor is responsible for releasing dynamic memory.

This makes `lab5.cpp` the orchestration layer and `bugtree` the data-management layer.

## Testing Architecture

The testing support lives in `test5.cpp` and `test5.h`.

These files define `debugtree`, a subclass of `bugtree` used only for inspection and verification. Because the tree internals are declared as `protected`, the derived class can examine structural details that the main application should not access directly.

`debugtree` adds three verification-oriented methods:

- `showRoot()` displays the current root node
- `countNodes(...)` recursively counts nodes in the tree
- `checkStructure(...)` validates the binary search tree ordering and compares the actual node count to `numBugs`

This is a useful testing design because it leaves the production interface small while still allowing detailed structural checks during development.

## File Responsibilities

- `lab5.cpp`: interactive command loop and command dispatch
- `lab5.h`: command constants and function declarations for the UI layer
- `bugtree.h`: tree class definition, node structure, and method contracts
- `bugtree.cpp`: implementation of the tree operations
- `test5.h`: declaration of the `debugtree` testing subclass
- `test5.cpp`: structural validation and behavior checks for the tree
- `makefile`: intended build targets for the interactive program and test program

## Current Implementation State

Based on the code currently present, the architecture is clearly defined, but the implementation is not yet complete.

`bugtree.cpp` currently provides:

- constructor
- destructor entry point
- node creation
- single-record formatting
- public print wrappers
- `lookup(...)`

The following methods are declared in `bugtree.h` but are not yet implemented in `bugtree.cpp`:

- `getByName(...)`
- `deallocate(...)`
- `printBugs(...)`
- `insert(..., bug*& b)`
- public `insert(...)`

As a result, the project does not currently link successfully, even though the intended architecture is already visible.

There is also a build issue in the current `makefile`: the recipe lines use spaces where `make` expects tab indentation. That prevents `make` from running until the indentation is corrected.

## Design 

The program follows a sound object-oriented structure for this assignment:

- the user interface is separated from the data structure logic
- tree ownership is centralized in one class
- recursive helpers are isolated behind a clean public API
- testing is handled through a derived debug class rather than exposing internals to the main program

Once the remaining tree methods are implemented, this design should support efficient insertion, lookup, sorted printing, and clean memory management for dynamically allocated nodes.
