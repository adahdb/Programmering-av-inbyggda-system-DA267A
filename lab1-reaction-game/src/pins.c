#include "pins.h"
#include "driver/gpio.h"
#include "esp_err.h"

#define LED_A_PIN    25
#define LED_B_PIN    33
#define BUTTON_A_PIN 26
#define BUTTON_B_PIN 27

/* initialises the 4 pins */
void initPins()
{
    // LEDs as outputs
    gpio_config_t configLED = {0};
    configLED.pin_bit_mask = (1ULL << LED_A_PIN) | (1ULL << LED_B_PIN);
    configLED.mode = GPIO_MODE_OUTPUT;
    configLED.pull_up_en = GPIO_PULLUP_DISABLE;
    configLED.pull_down_en = GPIO_PULLDOWN_DISABLE;
    configLED.intr_type = GPIO_INTR_DISABLE;
    ESP_ERROR_CHECK(gpio_config(&configLED));

    // No resistors on the LEDs: limit the output current (~5 mA)
    ESP_ERROR_CHECK(gpio_set_drive_capability(LED_A_PIN, GPIO_DRIVE_CAP_0));
    ESP_ERROR_CHECK(gpio_set_drive_capability(LED_B_PIN, GPIO_DRIVE_CAP_0));

    // Buttons as inputs with internal pull-up (pressed = LOW)
    gpio_config_t configButtons = {0};
    configButtons.pin_bit_mask = (1ULL << BUTTON_A_PIN) | (1ULL << BUTTON_B_PIN);
    configButtons.mode = GPIO_MODE_INPUT;
    configButtons.pull_up_en = GPIO_PULLUP_ENABLE;
    configButtons.pull_down_en = GPIO_PULLDOWN_DISABLE;
    configButtons.intr_type = GPIO_INTR_DISABLE;
    ESP_ERROR_CHECK(gpio_config(&configButtons));
}

/* switches LED A on if level!=0 or off if level==0 */
void setLEDA(uint8_t level)
{
    gpio_set_level(LED_A_PIN, level ? 1 : 0);
}

/* switches LED B on if level!=0 or off if level==0 */
void setLEDB(uint8_t level)
{
    gpio_set_level(LED_B_PIN, level ? 1 : 0);
}

/* returns 1 if button A is pressed, 0 otherwise */
uint8_t isButtonAPressed()
{
    return gpio_get_level(BUTTON_A_PIN) == 0;
}

/* returns 1 if button B is pressed, 0 otherwise */
uint8_t isButtonBPressed()
{
    return gpio_get_level(BUTTON_B_PIN) == 0;
}
