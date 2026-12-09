# Programmering av inbyggda system (DA267A)

Lab work from this course at Malmö University. The course covered programming microcontrollers in C with the ESP32 and Espressif's ESP-IDF framework, including GPIO, timers, interrupts, the ADC and FreeRTOS, together with data structures that suit embedded programs, such as circular buffers and linked lists, testing on the device, and state machines.

The labs build on each other. Lab 1 sets up the board, the pin handling and the debugger. Lab 3 adds timers, interrupts and the ADC in a guitar tuner. Labs 2 and 4 are data structures with on-device tests, and Lab 6 combines a debounced button interrupt with the circular buffer from Lab 2 in a state machine. All labs run on a NodeMCU-32S board and are built with PlatformIO.

| Lab | Folder | What it does |
|---|---|---|
| 1 | [lab1-reaction-game](lab1-reaction-game) | Two-player reaction game with LEDs, buttons and a random delay |
| 2 | [lab2-circular-buffer](lab2-circular-buffer) | Circular buffer queue with black-box and white-box tests |
| 3 | [lab3-guitar-tuner](lab3-guitar-tuner) | Guitar tuner that samples a microphone with a timer and the ADC and finds the frequency |
| 4 | [lab4-linked-lists](lab4-linked-lists) | Sorted singly and doubly linked lists with tests and a memory leak check |
| 6 | [lab6-elevator-state-machine](lab6-elevator-state-machine) | Elevator controller built as a state machine with a request queue |

The course also had an ethics part, handed in as a written report on generative AI at work and how it affects efficiency, sustainability and meaningful work. The report is not part of this repository.
