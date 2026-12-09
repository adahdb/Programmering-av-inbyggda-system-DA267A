# Lab 6: Elevator state machine

An elevator controller for a building with three floors, written in C with ESP-IDF on an ESP32 and built as a finite state machine. LEDs show where the elevator is, and a button adds the next travel request from a list.

## What the assignment required

The state machine had to be written with function pointers, where each state is a function and the current state is a pointer to one of them. The elevator serves three floors and carries one person at a time. Each travel request has a floor where the person gets on and a floor where they get off, and requests are served in the order they were made. Moving between two neighbouring floors takes five seconds, and the elevator waits five seconds at each stop while people get on and off.

Three LEDs show the elevator's floor, with only the current floor's LED on and all of them off while it moves. A push button takes the next of fifty travel requests from a list in the starter code, so requests that have been made but not served yet have to be stored somewhere. Reusing the circular buffer and the debounced button interrupt from the earlier labs was suggested. Assumptions about details the text left open had to be written in the code, and a short report with a drawing of the state machine was handed in together with the code.

## What was built

The state machine has three states. In IDLE the elevator waits at its floor until there is a request in the queue, and then goes to the floor where the person gets on. MOVING turns the LEDs off, waits five seconds and moves one floor, and repeats until the target floor is reached. STOPPED lights the floor's LED and waits five seconds, then either sets off towards the person's destination or, after they got off, goes back to IDLE. The elevator only stops at the floors where someone gets on or off.

The button uses a GPIO interrupt on the falling edge with a 250 ms debounce. The interrupt only counts the presses, and the main loop moves the new requests into the circular buffer from Lab 2, so the buffer is only used from one place. Presses made while the elevator is moving or waiting are kept and handled on the next turn of the loop. Every request, stop and passenger is printed on the serial monitor so it can be compared with the LEDs. The report with the state diagram is not part of this repository.

## How it works

The code is in `src`. `main.c` holds the three state functions, the loop that runs the current state, the button interrupt, the pin setup and the list of fifty requests, with the assumptions written at the top. `circular_buffer.c` and `circular_buffer.h` are the queue from Lab 2.

## Hardware, language and tools

NodeMCU-32S (ESP32), three LEDs on GPIO12, GPIO14 and GPIO27 for the upper, middle and lower floor, and a push button on GPIO26. Written in C with ESP-IDF and FreeRTOS in PlatformIO.
