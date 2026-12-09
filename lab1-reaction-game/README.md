# Lab 1: Reaction game

A two-player reaction game on an ESP32, written in C with ESP-IDF. After a random wait both LEDs light up, and the player who presses their button first wins. It was the first lab in the course and an introduction to GPIO, FreeRTOS delays and splitting code into modules.

## What the assignment required

The circuit has two LEDs and two push buttons on a breadboard. The buttons had to be read with the ESP32's internal pull-up resistors, so a pressed button reads low instead of floating. The pin handling was to be written as a separate `pins` module on top of ESP-IDF's `gpio_config`, `gpio_set_level` and `gpio_get_level`, and delays had to use FreeRTOS's `vTaskDelay` instead of busy waiting, so the watchdog does not reset the chip. A `random` module had to return a random time between two limits using the ESP32's hardware random number generator. The lab also introduced the ESP-Prog hardware debugger, and a working breakpoint was to be shown at the assessment.

The game flashes the LEDs to show that a round is starting, waits a random three to five seconds, lights both LEDs and declares the first button press the winner, whose LED then blinks. Stopping a player from winning by holding the button down, an integer-only random number and handling of `gpio_config` errors were optional.

## What was built

The game runs in an endless loop of rounds. Both LEDs flash three times, the program waits a random time between 3 and 5 seconds and lights both LEDs, and then polls the two buttons every 10 ms until one of them reads low. The winner's LED blinks five times and the result is printed on the serial monitor before the next round starts. The random wait comes from `esp_random()`, scaled from the full 32-bit range to the requested interval. Pins are named with `#define`s and every `gpio_config` call is checked with `ESP_ERROR_CHECK`. Holding a button down from the start is not prevented.

## How it works

The code is in `src`. `main.c` has the game loop and a helper that flashes the LEDs, `pins.c` and `pins.h` set up and drive the pins, and `random.c` and `random.h` produce the random delay.

## Hardware, language and tools

NodeMCU-32S (ESP32) on a breadboard, two LEDs on GPIO25 and GPIO33 and two push buttons on GPIO26 and GPIO27, and an ESP-Prog debugger. Written in C with ESP-IDF in PlatformIO.
