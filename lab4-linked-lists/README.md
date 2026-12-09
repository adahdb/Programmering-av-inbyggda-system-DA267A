# Lab 4: Linked lists

Sorted singly and doubly linked lists in C, with a test suite that runs on an ESP32. The lab was about dynamic memory and pointers, and about testing data structures thoroughly.

## What the assignment required

Both lists hold integers in ascending order and allow duplicates. For each list four functions had to be written, to set up the list, add an element at its sorted position, and remove the first and the last element. Nodes are created with `malloc` and released with `free`, and the functions return `INT_MIN` when something fails or the list is empty.

The tests had to cover normal use, edge cases such as an empty list, duplicates and lists with one or two elements, and white-box checks that look inside the lists. Those check that no pointers are broken, that the number of nodes matches what was added and removed, and for the doubly linked list that every node's `previous` points back to the node before it. A stress test with many random additions and removals was to show that no memory leaks. Each test had to state what it tests, why and what result is expected. A separate exercise had an AI coding agent generate the same project from a prompt, for comparison and discussion, and is not part of this folder.

## What was built

Adding an element walks the list until it finds the first larger value, so duplicates end up after equal values, with the start and end of the list as special cases. In the doubly linked list the `last` pointer is kept up to date, so removing the last element does not need a walk through the list.

`main.c` holds ten tests for each list, each marked with what, why and expected result, and prints PASS or FAIL with a total. Two helper functions walk a list and check the sort order, the end pointers, the links in both directions and the node count. The stress test adds 150 random values and removes 75 from random ends, checking the list after every step, and then compares the free heap before and after to look for leaks.

## How it works

The code is in `src`. `single_linked_list.c` and `double_linked_list.c` hold the list functions behind the headers from the course, and `main.c` holds the tests.

## Hardware, language and tools

NodeMCU-32S (ESP32), with the results read on the serial monitor. Written in C with ESP-IDF in PlatformIO.
