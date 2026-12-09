/*
 * Lab 3: guitar tuner.
*/

#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_attr.h"
#include "esp_timer.h"
#include "pins.h"
#include "sampler.h"
#include "notes.h"

#define LED_LOW_PIN 12
#define LED_HIGH_PIN 13
#define BUTTON_PIN 18

#define SAMPLING_FREQ 6000
#define TOLERANCE_HZ 3.0
#define PUSH_TIME_US 250000   // 250 ms debounce
#define ESP_INTR_FLAG_DEFAULT 0
#define NUMBER_OF_STRINGS 6

// Target frequency of each string, from the thinnest (1) to the thickest (6)
static const float targets[NUMBER_OF_STRINGS] = {329.63, 246.94, 196.00, 146.83, 110.00, 82.41};
static const char *target_names[NUMBER_OF_STRINGS] = {"E4", "B3", "G3", "D3", "A2", "E2"};

// Changed by the button interrupt
static volatile int current_string = 0;
static volatile uint64_t lastPush = -PUSH_TIME_US;

static void IRAM_ATTR buttonPress_handler(void *arg) {
    // disable interrupts for that pin
    gpio_intr_disable(BUTTON_PIN);

    // if enough time has passed since the button was last pressed
    // go to the next note
    uint64_t now = esp_timer_get_time();
    if (now - lastPush > PUSH_TIME_US) {
        lastPush = now;
        current_string++;
        if (current_string == NUMBER_OF_STRINGS) {
            current_string = 0;   // all strings tuned, start over
        }
        // start a new measurement window for the new string
        resetSampling();
    }

    // reactivate interrupts for that pin
    gpio_intr_enable(BUTTON_PIN);
}

void app_main() {
    // init LEDs and button pins
    initLEDPin(LED_LOW_PIN);
    initLEDPin(LED_HIGH_PIN);
    initButtonPin(BUTTON_PIN);

    // activate the interrupts for the GPIOs
    gpio_install_isr_service(ESP_INTR_FLAG_DEFAULT);

    // add the ISR handler for the given pin
    gpio_isr_handler_add(BUTTON_PIN, buttonPress_handler, NULL);

    // signal the user that it's time to start: flash both LEDs
    for (int i = 0; i < 3; i++) {
        setLED(LED_LOW_PIN, 1);
        setLED(LED_HIGH_PIN, 1);
        vTaskDelay(pdMS_TO_TICKS(300));
        setLED(LED_LOW_PIN, 0);
        setLED(LED_HIGH_PIN, 0);
        vTaskDelay(pdMS_TO_TICKS(300));
    }

    printf("--- Start!\n");
    startSampling(SAMPLING_FREQ);

    while (1) {
        // sample sound for 1 second
        vTaskDelay(pdMS_TO_TICKS(1000));

        int string = current_string;  
        float target = targets[string];
        float fr = getFrequency();
        char note[] = "1234";
        freq2note(fr, note);
        printf("String %d (%s, %.2f Hz): frequency is %.2f, note is %s\n",
               string + 1, target_names[string], target, fr, note);

        if (fr > target - TOLERANCE_HZ && fr < target + TOLERANCE_HZ) {
            // close enough: both LEDs
            setLED(LED_LOW_PIN, 1);
            setLED(LED_HIGH_PIN, 1);
        } else if (fr < target) {
            // too low
            setLED(LED_LOW_PIN, 1);
            setLED(LED_HIGH_PIN, 0);
        } else {
            // too high
            setLED(LED_LOW_PIN, 0);
            setLED(LED_HIGH_PIN, 1);
        }

        resetSampling();
    }
}
