/*
 * Lab 6: elevator controller as a finite state machine (function pointer approach).
 *
 * Hardware
 *   GPIO12  LED upper level  (level 2)
 *   GPIO14  LED middle level (level 1)
 *   GPIO27  LED lower level  (level 0)
 *   GPIO26  push button to GND (internal pull-up, interrupt on falling edge)
 *
 * Assumptions (not given in the specification)
 *   - Levels: 0 = LOWER, 1 = MIDDLE, 2 = UPPER.
 *   - The elevator starts at the LOWER level, idle.
 *   - Each button push takes the next travel need from the list and puts it
 *     last in the queue (circular buffer from Lab 2). Travel needs are served
 *     first come, first served, one passenger at a time.
 *   - The queue has room for all 50 travel needs, so it can never be full.
 *   - Origin and destination of a travel need are always different levels.
 *   - After the 50th push no more travel needs are added.
 *   - The elevator only stops at the origin and the destination of the
 *     current passenger, and passes other levels without stopping.
 *   - Travelling one level takes 5 s (all LEDs off). A stop takes 5 s (the
 *     LED of the level is on) while passengers enter or leave.
 *   - When the queue is empty the elevator waits where it is.
 */

#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_timer.h"
#include "esp_err.h"
#include "circular_buffer.h"

#define LED_PIN_LEVEL_UP 12
#define LED_PIN_LEVEL_MIDDLE 14
#define LED_PIN_LEVEL_DOWN 27
#define BUTTON_PIN 26

#define PUSH_TIME_US 250000 

#define LEVEL_LOWER  0
#define LEVEL_MIDDLE 1
#define LEVEL_UPPER  2

#define NUMBER_OF_TRAVEL_NEEDS 50
#define QUEUE_SIZE 50
#define TRAVEL_TIME_MS 5000   
#define STOP_TIME_MS   5000   

// Used to represent a travel need of a passenger.
struct travel_need {
    int origin;
    int destination;
};

// Used to not allow button pushes that are too close to each other in time
static volatile uint64_t lastPush = -PUSH_TIME_US;

// Number of accepted button pushes = how many travel needs have been generated.
static volatile int travel_need_counter = 0;

// The 50 travel needs from the startup code.
static volatile struct travel_need travel_needs[NUMBER_OF_TRAVEL_NEEDS];

// Queue of generated but not yet served travel needs (stores the index in travel_needs).
static int queue_data[QUEUE_SIZE];
static struct circularBuffer queue;
static int queued_counter = 0;   // how many travel needs have been put in the queue

// The elevator
static int current_level = LEVEL_LOWER;
static int target_level = LEVEL_LOWER;
static int current_need = -1;          
static int passenger_inside = 0;       

// ---- The state machine (function pointer approach) ----
// Every state is a function. It does its work and sets "state" to the next state.
typedef void (*state_function)(void);
static state_function state;

static void state_idle(void);
static void state_moving(void);
static void state_stopped(void);

static const char* level_name(int level) {
    if (level == LEVEL_UPPER) return "UPPER";
    if (level == LEVEL_MIDDLE) return "MIDDLE";
    return "LOWER";
}

static void wait_ms(int ms) {
    vTaskDelay(pdMS_TO_TICKS(ms));
}

// Shows the level of the elevator. level = -1 switches all LEDs off (travelling).
static void show_level(int level) {
    gpio_set_level(LED_PIN_LEVEL_UP, level == LEVEL_UPPER);
    gpio_set_level(LED_PIN_LEVEL_MIDDLE, level == LEVEL_MIDDLE);
    gpio_set_level(LED_PIN_LEVEL_DOWN, level == LEVEL_LOWER);
}

// Moves new button pushes from the interrupt into the queue.
// Done here and not in the interrupt, so the queue is only used by one task.
static void add_new_travel_needs(void) {
    while (queued_counter < travel_need_counter) {
        addElement(&queue, queued_counter);
        printf("Travel need %d added: %s -> %s\n", queued_counter,
               level_name(travel_needs[queued_counter].origin),
               level_name(travel_needs[queued_counter].destination));
        queued_counter++;
    }
}

// IDLE: standing still with the doors closed, waiting for a travel need.
static void state_idle(void) {
    show_level(current_level);
    int need = removeHead(&queue);
    if (need == INT_MIN) {
        wait_ms(10);   
        return;        
    }

    current_need = need;
    passenger_inside = 0;
    target_level = travel_needs[need].origin;
    printf("Serving travel need %d: %s -> %s\n", need,
           level_name(travel_needs[need].origin), level_name(travel_needs[need].destination));

    if (current_level == target_level) {
        state = state_stopped;   
    } else {
        state = state_moving;
    }
}

// MOVING: travelling one level towards the target, all LEDs off.
static void state_moving(void) {
    show_level(-1);
    wait_ms(TRAVEL_TIME_MS);
    if (target_level > current_level) {
        current_level++;
    } else {
        current_level--;
    }

    if (current_level == target_level) {
        state = state_stopped;  
    } else {
        printf("Passing %s\n", level_name(current_level));
        // stay in MOVING and travel the next level, LEDs stay off
    }
}

// STOPPED: at the target level, passengers enter or leave during 5 s.
static void state_stopped(void) {
    show_level(current_level);
    printf("Stopped at %s\n", level_name(current_level));
    wait_ms(STOP_TIME_MS);

    if (passenger_inside == 0) {
        // the passenger has entered, go to the destination
        passenger_inside = 1;
        target_level = travel_needs[current_need].destination;
        printf("Passenger %d entered, going to %s\n", current_need, level_name(target_level));
        state = state_moving;
    } else {
        // the passenger has left
        printf("Passenger %d left at %s\n", current_need, level_name(current_level));
        current_need = -1;
        state = state_idle;
    }
}

// This function is called when button is pushed
static void handle_push(void *arg) {
    (void)arg;

    // Disable interrupts
    gpio_intr_disable(BUTTON_PIN);

    // Get the current time
    uint64_t now = esp_timer_get_time();

    // If enough time passed, we should consider this event as a genuine push
    if ((now - lastPush) > PUSH_TIME_US) {
        lastPush = now;
        // A new travel need: the main loop puts it in the queue.
        if (travel_need_counter < NUMBER_OF_TRAVEL_NEEDS) {
            travel_need_counter++;
        }
    } // else ignore

    // Re-enable interrupts
    gpio_intr_enable(BUTTON_PIN);
}

void app_main() {

    //Initialize travel needs (50 randomly generated travel needs)
    travel_needs[0].origin = 2; travel_needs[0].destination = 1;
    travel_needs[1].origin = 1; travel_needs[1].destination = 2;
    travel_needs[2].origin = 1; travel_needs[2].destination = 2;
    travel_needs[3].origin = 0; travel_needs[3].destination = 2;
    travel_needs[4].origin = 2; travel_needs[4].destination = 1;
    travel_needs[5].origin = 0; travel_needs[5].destination = 2;
    travel_needs[6].origin = 1; travel_needs[6].destination = 2;
    travel_needs[7].origin = 1; travel_needs[7].destination = 0;
    travel_needs[8].origin = 0; travel_needs[8].destination = 1;
    travel_needs[9].origin = 1; travel_needs[9].destination = 0;
    travel_needs[10].origin = 1; travel_needs[10].destination = 2;
    travel_needs[11].origin = 0; travel_needs[11].destination = 1;
    travel_needs[12].origin = 0; travel_needs[12].destination = 2;
    travel_needs[13].origin = 0; travel_needs[13].destination = 1;
    travel_needs[14].origin = 0; travel_needs[14].destination = 2;
    travel_needs[15].origin = 0; travel_needs[15].destination = 1;
    travel_needs[16].origin = 2; travel_needs[16].destination = 1;
    travel_needs[17].origin = 2; travel_needs[17].destination = 1;
    travel_needs[18].origin = 1; travel_needs[18].destination = 0;
    travel_needs[19].origin = 2; travel_needs[19].destination = 1;
    travel_needs[20].origin = 1; travel_needs[20].destination = 0;
    travel_needs[21].origin = 0; travel_needs[21].destination = 1;
    travel_needs[22].origin = 1; travel_needs[22].destination = 2;
    travel_needs[23].origin = 0; travel_needs[23].destination = 2;
    travel_needs[24].origin = 2; travel_needs[24].destination = 1;
    travel_needs[25].origin = 1; travel_needs[25].destination = 0;
    travel_needs[26].origin = 1; travel_needs[26].destination = 2;
    travel_needs[27].origin = 0; travel_needs[27].destination = 2;
    travel_needs[28].origin = 1; travel_needs[28].destination = 0;
    travel_needs[29].origin = 1; travel_needs[29].destination = 2;
    travel_needs[30].origin = 0; travel_needs[30].destination = 1;
    travel_needs[31].origin = 1; travel_needs[31].destination = 2;
    travel_needs[32].origin = 0; travel_needs[32].destination = 2;
    travel_needs[33].origin = 0; travel_needs[33].destination = 2;
    travel_needs[34].origin = 1; travel_needs[34].destination = 2;
    travel_needs[35].origin = 2; travel_needs[35].destination = 1;
    travel_needs[36].origin = 0; travel_needs[36].destination = 2;
    travel_needs[37].origin = 1; travel_needs[37].destination = 0;
    travel_needs[38].origin = 0; travel_needs[38].destination = 2;
    travel_needs[39].origin = 2; travel_needs[39].destination = 1;
    travel_needs[40].origin = 0; travel_needs[40].destination = 1;
    travel_needs[41].origin = 0; travel_needs[41].destination = 1;
    travel_needs[42].origin = 0; travel_needs[42].destination = 1;
    travel_needs[43].origin = 1; travel_needs[43].destination = 0;
    travel_needs[44].origin = 0; travel_needs[44].destination = 2;
    travel_needs[45].origin = 2; travel_needs[45].destination = 1;
    travel_needs[46].origin = 2; travel_needs[46].destination = 1;
    travel_needs[47].origin = 2; travel_needs[47].destination = 1;
    travel_needs[48].origin = 0; travel_needs[48].destination = 2;
    travel_needs[49].origin = 1; travel_needs[49].destination = 0;

    esp_err_t res;
    gpio_config_t config = {0};

    // Configure the three LED pins as outputs
    config.pin_bit_mask = (1ULL << LED_PIN_LEVEL_UP) | (1ULL << LED_PIN_LEVEL_MIDDLE) | (1ULL << LED_PIN_LEVEL_DOWN);
    config.mode = GPIO_MODE_OUTPUT;
    res = gpio_config(&config);
    ESP_ERROR_CHECK(res);

    // No resistors on the breadboard: limit the current (about 5 mA)
    gpio_set_drive_capability(LED_PIN_LEVEL_UP, GPIO_DRIVE_CAP_0);
    gpio_set_drive_capability(LED_PIN_LEVEL_MIDDLE, GPIO_DRIVE_CAP_0);
    gpio_set_drive_capability(LED_PIN_LEVEL_DOWN, GPIO_DRIVE_CAP_0);

    // Configure pin BUTTON_PIN as input, pull up and with interrupts on the negative edge
    gpio_config_t button = {0};
    button.pin_bit_mask = 1ULL << BUTTON_PIN;
    button.mode = GPIO_MODE_INPUT;
    button.pull_up_en = GPIO_PULLUP_ENABLE;
    button.intr_type = GPIO_INTR_NEGEDGE;
    res = gpio_config(&button);
    ESP_ERROR_CHECK(res);

    // Activate the interrupts for the GPIOs
    res = gpio_install_isr_service(0);
    ESP_ERROR_CHECK(res);

    // Add a handler to the ISR for pin BUTTON_PIN
    res = gpio_isr_handler_add(BUTTON_PIN, handle_push, NULL);
    ESP_ERROR_CHECK(res);

    initCircularBuffer(&queue, queue_data, QUEUE_SIZE);

    printf("Elevator ready at %s. Push the button to add travel needs.\n", level_name(current_level));
    state = state_idle;

    // The elevator: run the current state, forever.
    while(1) {
        add_new_travel_needs();
        state();
    }
}