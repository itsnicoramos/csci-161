# Bonus Lab: Bug Tree Removal and Assignment

## Overview

This project extends the Lab 5 bug tracker with two major capabilities:

- removing a bug from a binary search tree by name
- copying one bug tree into another through an overloaded assignment operator

The result is a fuller tree-based bug tracker that supports insertion, lookup, filtered printing, deletion, and deep copying while preserving valid binary search tree ordering.

Each bug record stores:

- `name`: a one-word identifier
- `desc`: a one-line description
- `file`: the file associated with the bug

## Why This Lab Matters

Lab 5 established the core `bugtree` design. This bonus lab finishes the missing ownership and mutation work that makes the tree substantially more realistic:

- deletion must handle leaf nodes, one-child nodes, and two-child nodes correctly
- copying must duplicate tree contents rather than share nodes
- the public interface must remain simple even though the internal logic is recursive

That combination makes this lab a good demonstration of pointer manipulation, copy control, and binary search tree invariants.

## User-Facing Programs

This folder builds two executables:

- `bonusx`: the interactive command-line application
- `testbx`: the structural test driver for the bonus features

The interactive program works with two `bugtree` objects so that tree assignment and tree switching can be tested directly from the UI.

## Interactive Commands

`bonusx` supports the following commands:

- `H`: show the help menu
- `Q`: quit the program
- `P`: print all bugs in the current tree in sorted order
- `F`: print only bugs in the current tree that match a file name
- `I`: insert a new bug into the current tree
- `L`: look up a bug by name in the current tree
- `R`: remove a bug by name from the current tree
- `D`: copy tree 1 into tree 2 using `operator=`
- `S`: switch between tree 1 and tree 2

This gives the program a straightforward two-tree workflow:

1. Build or edit tree 1.
2. Duplicate tree 1 into tree 2.
3. Switch to tree 2.
4. Remove or inspect bugs without changing tree 1.

## Data Structure Design

The central class is `bugtree`, which stores bugs in a binary search tree ordered by `name`.

Each node contains:

- `name`
- `desc`
- `file`
- `left`
- `right`

The tree object itself maintains:

- `root`: pointer to the root node
- `numBugs`: count of active bug records

Ordering rule:

- names smaller than the current node go into the left subtree
- names greater than the current node go into the right subtree

Because of that ordering, lookup, insertion, and removal only need to follow one subtree path at a time rather than search the full structure.

## Bonus Operations

The bonus work centers on these methods in `bugtree.cpp`:

- `remove(string name, bug* &b)`: recursive removal inside a subtree
- `smallest(bug* b)`: finds the leftmost node in a subtree
- `largest(bug* b)`: finds the rightmost node in a subtree
- `copyAllFrom(bug* b)`: performs a pre-order copy into the current tree
- `remove(string name)`: public wrapper for tree deletion
- `operator=(const bugtree& b)`: deep-copy assignment

For two-child deletion, the implementation replaces the target node with its in-order successor from the right subtree and then removes that successor node recursively. That preserves binary search tree validity.

## Testing and Validation

The bonus test driver checks both behavior and structure.

`testbx` verifies:

- assignment from one tree to another
- deletion of a leaf node
- deletion of a node with only a right child
- deletion of a node with only a left child
- deletion of a node with two children
- consistency between `numBugs` and the actual node count
- preservation of valid BST ordering after each change

The `debugtree` subclass in `testb.h` and `testb.cpp` exists only for this structural inspection layer.

## File Guide

- `bonus.cpp`: interactive program with two working trees
- `bonus.h`: command constants and front-end declarations
- `bugtree.h`: provided class definition and method contracts
- `bugtree.cpp`: tree implementation, including the bonus methods
- `testb.h`: debug subclass declaration
- `testb.cpp`: structural test harness
- `makefile`: build targets for `bonusx` and `testbx`

## Build and Run

From this folder:

```bash
make
./bonusx
./testbx
make clean
```

## Visitor Notes

If you are browsing the repository from the top level, this folder is best viewed after `lab5`, since it directly extends the Lab 5 bug tree design. It is the strongest example in the repo of:

- recursive tree mutation
- deep-copy semantics in a custom class
- preserving data structure invariants after destructive operations

## Summary

This bonus lab turns the Lab 5 bug tree into a more complete data structure. It keeps the same BST foundation but adds deletion, deep-copy assignment, a two-tree command interface, and structural tests that confirm the tree remains valid after each operation.
