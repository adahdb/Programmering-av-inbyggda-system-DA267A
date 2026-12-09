# Lab 2: Circular buffer

A first-in, first-out queue of integers built on a circular buffer, written in C with ESP-IDF and tested on an ESP32. The buffer from this lab was later reused in Lab 6.

## What the assignment required

The buffer is an array with a head index for the oldest element and a tail index for the newest, and both wrap around to the start of the array when they reach the end. The functions to write were adding an element, removing the oldest element, checking whether a value is in the buffer, removing every element with a given value, and printing the buffer. Each returns the value on success and `INT_MIN` on failure.

A circular buffer has a classic problem, since head and tail point to the same place both when the buffer is empty and when it is full. The task was to solve this, if needed by changing the buffer's struct, and to choose and justify what happens when an element is added to a full buffer. The lab also asked for two sets of tests. Black-box tests check the behaviour from the outside, such as adding and removing one, two or more elements than fit. White-box tests check the array contents and the head and tail indices after each operation, including cases where the data wraps around the end of the array.

## What was built

The struct got an extra `count` field, so empty means a count of zero and full means a count equal to the size, and the indices move with the modulo operator. A full buffer refuses new elements instead of overwriting old ones. Removing every copy of a value is done by taking each element out once and putting back the ones that do not match, which keeps the order.

`main.c` is a test program that runs all the black-box tests and the white-box tests for every function on the ESP32 and prints PASS or FAIL for each check, with a total at the end. A helper moves the head to a chosen position first, so the wrap-around cases can be set up on purpose.

## How it works

The code is in `src`. `circular_buffer.h` and `circular_buffer.c` hold the buffer, and `main.c` holds the tests.

## Hardware, language and tools

NodeMCU-32S (ESP32), with the results read on the serial monitor. Written in C with ESP-IDF in PlatformIO.
