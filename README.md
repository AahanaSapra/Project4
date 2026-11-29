# Project 4 — MiniHub Collections Tool

This starter uses `src/main.cpp` as an automated test runner. When you build and run the project, it prints PASS/FAIL checks for `ItemHandle`, `HashTable`, `BST`, the sorting functions, and `Engine`.

The provided tests will fail at first because several source files contain TODO stubs. Complete the required implementations, rebuild, and rerun until the visible summary reports `Failed: 0`.

The provided test runner is a development aid. Passing all provided tests does not guarantee full credit. Additional tests consistent with the published project specification may be used during grading.

---

## Build and Run

Run all commands from the project folder that contains `README.md`, `data/`, `golden/`, and `src/`. The path `data/sample_small.csv` is relative to this working directory.

### macOS / Linux / MinGW

```bash
g++ -std=c++17 -O2 src/*.cpp -o minihub
./minihub
```

### Windows executable name

```bash
g++ -std=c++17 -O2 src/*.cpp -o minihub.exe
./minihub.exe
```

If you use an IDE, add all `.cpp` files under `src/` to a console project and set the working directory to the outer project folder so that `data/sample_small.csv` can be found.

---

## Files You Will Work On

You will primarily edit these files in `src/`:

- `hashtable.cpp` — implement chained hash-table `insert`, `find`, and `erase`.
- `bst.cpp` — implement BST insertion, search, inorder traversal, strict validity checking, and deletion for leaf, one-child, and two-child cases.
- `sorts.cpp` — implement stable insertion sort and stable merge sort.
- `engine.cpp` — implement `add` and `eraseByName` so the hash table and BST remain consistent.

The following files are implemented for you and should not be modified unless specifically instructed:

- `item.h` / `item.cpp`
- `provided.h` / `provided.cpp`

In the starter, `findByName`, `listInOrder`, and `sortSnapshot` are already written as thin wrapper functions. You do not need to rewrite them. They will work correctly after you implement the hash table, BST, and sorting functions on which they depend. `loadCSV` is also provided and should not be changed.

---

## Required Behaviors

### Hash Table

The hash table uses separate chaining. You may use `std::hash<std::string>` to compute the hash value and use the bucket count to obtain the bucket index.

- Inserting a new key returns `true`.
- Inserting an existing key updates its stored value and returns `false`.
- Implement both const and non-const versions of `find`.
- `erase` returns `true` only when a key was removed.

### BST

Within the standalone BST, two items are duplicates when they have the same name and category. Price does not distinguish BST duplicates.

- Ignore duplicate insertions.
- Perform inorder traversal using `operator<`.
- Implement deletion for a leaf, a node with one child, and a node with two children.
- For the two-child case, use the inorder successor, which is the minimum node in the right subtree.
- `detachMin` should remove the minimum node from a subtree and return the updated subtree root.
- `isValidBST` must perform a strict lower-bound/upper-bound validity check.

### Engine

The Engine maintains one item per name because the hash table is indexed by name. If `Engine::add` receives an item whose name already exists, it must return `false` and leave both the hash table and BST unchanged, even when the new item has a different category or price.

The standalone `HashTable::insert` function still follows its own rule: inserting an existing key updates the stored value and returns `false`.

All Engine add and erase operations must update both internal data structures or neither.

### Sorting

You must implement insertion sort, merge sort, and the merge step yourself.

Do not use:

- `std::sort`
- `std::stable_sort`
- `std::merge`
- another ready-made sorting algorithm

You may use helper functions, recursive index ranges, temporary vectors, `reserve`, `push_back`, `emplace_back`, and O(n) auxiliary memory for merge sort.

Both insertion sort and merge sort must support ascending and descending order and must remain stable. During a merge, when two elements are equivalent under the requested ordering, take the element from the left half first.

---

## Permitted STL Clarifications

You may use:

- `auto` for iterator declarations;
- `push_back`, `emplace_back`, and `reserve`;
- `std::hash<std::string>`;
- helper functions written by you in the appropriate `.cpp` file.

You may not replace the required structures or algorithms with `std::unordered_map`, `std::map`, `std::set`, or library sorting and merging functions.

Use only the headers permitted by the project specification. Headers already present in provided starter files are allowed and should not be removed.

---

## Output Format

The item print format must match exactly:

```text
Category: <Cat> | Name: <Name> | Price : <Price>
```

---

## Data and Reference Files

- `data/sample_small.csv` is used by the test runner.
- `golden/session1.txt` is provided only as a reference example. The starter code does not read it, and you do not need to modify it.

---

## Report — exactly `report.txt`

Include a plain-text file named **`report.txt`** at the ZIP root. One page maximum (roughly 500 words). Include:
1. Your name and UCLA ID; completion status and any known limitations.
2. Big-O best/average/worst time complexity, where applicable, for hash-table insert/find/erase; BST insert/contains/erase and inorder traversal; insertion sort and merge sort. State assumptions, and identify sorting stability.
3. A brief explanation of two-child BST deletion using the inorder successor.
4. One design choice or guardrail, such as Engine's one-item-per-name rule.

A missing, incorrectly named, or unreadable report results in a **10-point deduction**, not an automatic zero, if the ZIP and source files are otherwise gradable.

## ZIP Submission — Fall 2026

Submit exactly one ZIP named **`lastname_firstname_proj4.zip`**, with the following contents **directly at the ZIP root** (no enclosing project folder):

```text
README.md
report.txt
data/
    sample_small.csv
golden/
    session1.txt
src/
    main.cpp
    provided.h
    provided.cpp
    item.h
    item.cpp
    bst.h
    bst.cpp
    hashtable.h
    hashtable.cpp
    sorts.h
    sorts.cpp
    engine.h
    engine.cpp
```

No additional source files, binaries, build folders, IDE project folders, or unrelated files. Ordinary system-generated metadata (`__MACOSX/`, `.DS_Store`, `Thumbs.db`) is ignored.

**Automatic zero:** an enclosing folder, missing required project directories/source files, incorrect source-file placement, an unreadable or non-ZIP archive, or failure to compile/link with the staff test driver. A missing report is instead subject to the 10-point deduction above.

Before uploading, extract the ZIP into an empty folder and verify the exact structure. The staff autograder replaces `src/main.cpp` with its own tests. You may add local tests during development; restore the starter `main.cpp` before submitting.

**Due: Monday, November 30, 2026 at 9:00 p.m. Pacific Time (Canvas).** Follow the Fall 2026 syllabus/Canvas policy for late submissions; no summer-term rate is implied.
