#include "pins.h"
#include "driver/gpio.h"

void initLEDPin(uint8_t pinN) {
    gpio_config_t config = {0};
    config.pin_bit_mask = 1ULL << pinN;
    config.mode = GPIO_MODE_OUTPUT;
    gpio_config(&config);
    // No resistors on the breadboard: limit the current (about 5 mA)
    gpio_set_drive_capability(pinN, GPIO_DRIVE_CAP_0);
    gpio_set_level(pinN, 0);
}

void initButtonPin(uint8_t pinN) {
    gpio_config_t config = {0};
    config.pin_bit_mask = 1ULL << pinN;
    config.mode = GPIO_MODE_INPUT;
    config.pull_up_en = GPIO_PULLUP_ENABLE;
    config.intr_type = GPIO_INTR_NEGEDGE;   // the pin goes from 1 to 0 when pressed
    gpio_config(&config);
}

void setLED(uint8_t pinN, uint8_t level) {
    gpio_set_level(pinN, level != 0);
}
