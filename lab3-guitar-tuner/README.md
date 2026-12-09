# Lab 3: Guitar tuner

A guitar tuner on an ESP32, written in C with ESP-IDF. A microphone is sampled with the ADC at 6000 samples per second, the frequency of the note is worked out from the signal, and two LEDs show whether the string is too low, too high or in tune. The lab was about timers, interrupts and the ADC.

## What the assignment required

The circuit has an amplified microphone module, two LEDs and a push button. The microphone signal was first looked at on an oscilloscope and plotted from the ADC values, since it sits on a DC offset of about 1.25 V. The microphone had to be read with the ADC in oneshot mode at 12 bits, driven by a periodic timer at 6000 Hz, and the frequency found by counting how often the signal crosses its centre level during about one second.

The code was to be split into modules. `sampler` starts and stops the sampling, returns the measured frequency and resets the measurement window. `notes` turns a frequency into a note name with the formula n = 12·log2(f/440). `pins` sets up the LEDs and the button. The button had to use a GPIO interrupt with debouncing and step through the six guitar strings, from E4 down to E2. One LED means the note is too low, the other too high, and both mean it is within about 3 Hz of the target. Rejecting impossible crossings, generating a test tone with the DAC and a better frequency estimator were optional.

## What was built

A periodic `esp_timer` calls the sampling function 6000 times a second, and each call reads ADC1 on GPIO32. The centre level is not a fixed value but the average of the samples in the previous window, so it follows the microphone's DC offset by itself. Crossings in both directions are counted, and the frequency is the number of crossings divided by twice the time between the first and last sample, measured with `esp_timer_get_time()`.

Every second the main loop reads the frequency, turns it into a note name, prints the string, target, frequency and note on the serial monitor, sets the LEDs and starts a new measurement window, while the timer keeps sampling. The button interrupt reacts on the falling edge, ignores presses closer than 250 ms to the last one, and steps to the next string. Both LEDs flash at start-up to show that the tuner is ready. The button does not restart the current measurement window, which the lab text also asked for.

## How it works

The code is in `src`. `main.c` holds the table of target frequencies, the button interrupt and the main loop. `sampler.c` sets up the ADC and the timer and counts the crossings, `notes.c` converts frequencies to note names, and `pins.c` sets up the GPIO pins. `platformio.ini` and `sdkconfig.nodemcu-32s` hold the build settings.

## Hardware, language and tools

NodeMCU-32S (ESP32), an amplified microphone module on GPIO32, LEDs on GPIO12 and GPIO13 and a push button on GPIO18, plus an oscilloscope and Teleplot for looking at the signal. Written in C with ESP-IDF in PlatformIO.
