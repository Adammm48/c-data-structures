# C Data Structures & Algorithms

Implementations of classic data structures and algorithms in C, including sorting algorithms on linked lists, the Shunting Yard algorithm for expression parsing, an RPN evaluator, and an ARM-to-C algorithm translation. Developed as coursework for COMP1005: Programming and Algorithms at the University of Nottingham.

## Tech Stack

- **Language:** C (ANSI C, `gcc -ansi -pedantic-errors`)
- **Memory management:** Manual (`malloc`/`free`), validated with `valgrind`
- **Build:** Makefile
- **Testing:** GitLab CI/CD auto-graded pipeline

## Tasks Overview

### Task 1 — Insertion Sort on Linked Lists

Implementation of the insertion sort algorithm operating directly on a singly linked list (not an array).

- Uses a provided linked list library (`linked_list.h`)
- Correctly frees all dynamically allocated memory (0 valgrind errors)
- Sorts strings lexicographically

### Task 2 — Merge Sort on Linked Lists

Implementation of merge sort on a linked list — significantly more efficient than insertion sort for large inputs (O(n log n) vs O(n²)).

- Recursive or iterative implementation (either valid)
- Implements a helper `merge_two_sorted_lists` function
- Correctly handles the split-point finding without extra memory

### Task 3 — Shunting Yard Algorithm (Infix → Postfix)

Implementation of Dijkstra's Shunting Yard algorithm to convert mathematical expressions from infix notation to postfix (Reverse Polish Notation), using the provided stack and queue libraries.

**Supported operators:** `+`, `-`, `*`, `/`, `^` (with correct precedence and associativity)  
**Supports:** parentheses `( )`, positive/negative signed numbers, whitespace in input, invalid input detection

**Example:**
```
Input:  5+2-3*4/2^((1.43+2.57)/3)
Output: 5 2 + 3 4 * 2 1.43 2.57 + 3 / ^ / -
```

### Task 4 — RPN Evaluator

Evaluates mathematical expressions in postfix notation using a stack. Builds directly on Task 3's output.

**Example:**
```
Input:  5+2-3*4/2^((1.43+2.57)/3)
Output: 2.23779683
```

### Task 5 — ARM Assembly to C Translation

Given an ARM32 assembly routine, reverse-engineer the algorithm and implement an equivalent function in C. Tests understanding of ARM calling conventions, register usage, and low-level string manipulation.

**Example:**
```
Input:  "a ,9h,9hthax9ah9a8,4z"
Output: this is a test string
```

---

## Building and Testing

```bash
# Task 1
make task1_test_run
make task1_test_memcheck   # 0 valgrind errors expected

# Task 2
make task2_test_run
make task2_test_memcheck

# Task 3
make task3_tests_run
make task3_tests_memcheck

# Task 4
make task4_tests_run
make task4_tests_memcheck

# Task 5
make task5_test_run
make task5_test_memcheck
```

## Project Structure

```
├── sort.h / sort.c          # Tasks 1 & 2: insertion sort, merge sort
├── rpn.h / rpn.c            # Tasks 3 & 4: Shunting Yard, RPN evaluator
├── algorithm.h / algorithm.c # Task 5: ARM-to-C translation
├── linked_list.h / linked_list.c  # Provided library (not modified)
├── stack.h / stack.c        # Provided library (not modified)
├── queue.h / queue.c        # Provided library (not modified)
├── task5.s                  # Original ARM32 assembly (not modified)
└── Makefile
```

## Key Concepts

- **Linked list traversal and splicing** without extra memory allocation
- **Operator precedence and associativity** encoded in the Shunting Yard algorithm
- **Stack-based expression evaluation** — why postfix notation doesn't need parentheses
- **Reading ARM assembly:** identifying function prologues/epilogues, register roles (R0–R3 for args, LR for return address, stack pointer manipulation)
- **Valgrind discipline:** tracking every `malloc` to a corresponding `free`

## What I Learned

- Why merge sort outperforms insertion sort on linked lists (no random access cost)
- How operator precedence and associativity rules translate directly into algorithm logic
- The equivalence between parsing and stack-based computation
- How to read ARM32 assembly well enough to re-implement an unknown algorithm in C

## University Context

COMP1005: Programming and Algorithms — University of Nottingham, Autumn 2025  
Individual coursework — 5 tasks, each auto-graded via GitLab CI/CD pipeline  
CW05 worth 20% of final module mark
