# Lab 3 Item Ranking System

A command-line C++ program that loads a list of items from a file, runs
head-to-head matchups between them using an Elo-style ranking algorithm,
sorts the results using a hand-built recursive merge sort on a doubly-linked
list, and writes the updated rankings back to the same file.

---

## What It Does

- Reads a list of ranked items from a plain-text file
- Prompts the user to run a chosen number of head-to-head matchups
- For each matchup, randomly selects two distinct items and asks the user
  to pick a winner (or declare a draw)
- Updates both items' ranks using the Elo formula after each matchup
- Sorts the final rankings from lowest to highest using recursive merge sort
- Writes the updated rankings back to the original file

---

## Usage

```
make
# or on Debian/Linux lab machines
make CXX=c++
./lab3x <rankings_file>
```

### Rankings File Format

Each line must contain a positive integer rank followed by a description:

```
1000 Pizza
1000 Sushi
1000 Tacos
1000 Burger
```

Lines with an invalid rank (zero or negative) or a blank description are
silently skipped during loading.

---

## Architecture

The program is split into four source files with clear separation of concerns.

```
lab3.cpp / lab3.h       — program entry point and user interaction
ranking.cpp / ranking.h — data structures, file I/O, ranking logic, sort
test3.cpp / test3.h     — unit tests for every ranking function
makefile                — builds lab3x (main program) and test3x (tests)
```

### Data Structures

Two structs form the core of the system, both defined in `ranking.h`.

**`ItemRank`** — a single node in the list:

| Field         | Type       | Purpose                          |
|---------------|------------|----------------------------------|
| `rank`        | `int`      | Elo-style numeric rank           |
| `description` | `std::string` | Name or label for the item       |
| `next`        | `ItemRank*`| Pointer toward the back of list  |
| `prev`        | `ItemRank*`| Pointer toward the front of list |

**`ItemList`** — the container:

| Field   | Type       | Purpose                        |
|---------|------------|--------------------------------|
| `front` | `ItemRank*`| Pointer to the first node      |
| `back`  | `ItemRank*`| Pointer to the last node       |
| `size`  | `int`      | Number of nodes currently held |

The list is doubly-linked and hand-built — no C++ standard library
containers are used.

### Linked List Operations (`ranking.cpp`)

| Function        | Description                                          |
|-----------------|------------------------------------------------------|
| `initList`      | Sets front/back to null, size to 0                   |
| `insertBack`    | Appends a node to the back of the list               |
| `removeFront`   | Detaches and returns the front node (caller frees)   |
| `getNthItem`    | Returns a pointer to the Nth node (1-indexed)        |
| `deallocate`    | Frees all nodes and resets the list to empty         |

### Ranking Logic (`ranking.cpp`)

| Function           | Description                                              |
|--------------------|----------------------------------------------------------|
| `readRankings`     | Parses the file line by line into the linked list        |
| `writeRankings`    | Writes every node back to the file as `rank description` |
| `validDescription` | Returns true if a string has at least one non-whitespace character |
| `calcNewRank`      | Elo formula: `newRank = RankX + K * (score - expected)`  |
| `getChoice`        | Presents two items to the user, returns 1.0/0.5/0.0     |
| `runMatchup`       | Picks two random items, runs a matchup, updates ranks    |

### Merge Sort (`ranking.cpp`)

The sort is fully recursive and operates directly on the linked list —
no arrays or helper buffers are used.

```
msortRanks(list)
│
├── base case: size <= 1 → return
│
├── split list in half into left and right sublists
│   (using removeFront / insertBack)
│
├── msortRanks(left)   ← recursive
├── msortRanks(right)  ← recursive
│
└── merge(left, right, list)
    └── repeatedly removeFront from whichever source has the smaller rank
        and insertBack into destination until both sources are empty
```

`merge` drains both source lists completely, leaving them empty and the
destination fully sorted in ascending rank order.

### Program Flow (`lab3.cpp`)

```
1. welcome()          print program intro
2. checkUsage()       validate argc/argv — must have exactly one argument
3. readRankings()     load file into linked list
4. getNumMatches()    prompt user for number of matchups
5. loop N times
     runMatchup()     random pair → user picks winner → Elo update
6. msortRanks()       sort list lowest to highest
7. writeRankings()    overwrite file with updated sorted rankings
8. deallocate()       free all heap memory
```

---

## Unit Tests

Run the test binary to verify every function independently:

```
make test3x
./test3x
```

Tests cover:

| Test                  | What It Verifies                                      |
|-----------------------|-------------------------------------------------------|
| `testInitList`        | Empty list state after initialization                 |
| `testInsertBack`      | Single insert, double insert, null guard              |
| `testRemoveFront`     | Empty list, single node, two-node removal             |
| `testGetNthItem`      | Valid indices, boundary values, out-of-range          |
| `testValidDescription`| Non-empty strings pass, whitespace-only strings fail  |
| `testDeallocate`      | Nodes freed, list reset, double-deallocate safe       |
| `testCalcNewRank`     | Invalid inputs, win/loss/draw math, floor clamp       |
| `testMerge`           | Interleaved merge, both sources emptied               |
| `testMsortRanks`      | Sorted, reverse, duplicates, single node, empty list  |

---

## Build

```
make          # builds both lab3x and test3x
make CXX=c++  # useful on Linux machines where the compiler command is c++
make lab3x    # builds main program only
make test3x   # builds test binary only
make clean    # removes all object files and binaries
```

Compiled with `-Wall -Wextra -pedantic -std=c++17 -g`.

If you move the folder between machines, run `make clean` first or rebuild on the
target machine so old object files and binaries are not reused across platforms.

---

## Requirements

- C++17 compiler available as `c++`, `g++`, or `clang++`
- No external libraries — standard library only (`iostream`, `fstream`, `string`, `cstdlib`, `ctime`)
- No use of `std::list`, `std::sort`, or any STL container/algorithm for the core data structure or sorting
