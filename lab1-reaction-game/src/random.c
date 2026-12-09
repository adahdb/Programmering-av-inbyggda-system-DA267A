#include "random.h"
#include "esp_random.h"
#include <stdint.h>

/* Returns a random number of milliseconds between min and max,
   using the ESP32 hardware random number generator. */
int getRandommsecs(int min, int max) {
    uint32_t random = esp_random();                 // get 32-bit random value
    float converted = (float)random / UINT32_MAX; // convert to 0.0–1.0
    int result = min + (int)(converted * (max - min)); // scale to [min, max)
    return result;
}
