#include "sampler.h"
#include <stddef.h>
#include <esp_adc/adc_oneshot.h>
#include <soc/adc_channel.h>
#include "esp_timer.h"

// Variables used only in this module (static). The ones used in the
// timer callback are volatile.
static adc_oneshot_unit_handle_t adc1_handle = NULL;
static esp_timer_handle_t timer = NULL;
static volatile int lastSample = -1;      // -1 = no sample yet
static volatile int crossings = 0;        // number of times the signal crossed the average
static volatile int64_t firstTime = 0;    // time of the first sample (us)
static volatile int64_t lastTime = 0;     // time of the latest sample (us)
static volatile long sum = 0;             // sum of the samples, to compute the average
static volatile int count = 0;            // number of samples

// The average value of the signal (the 1.25 V DC offset of the microphone).
// Starts with a guess and is then measured from the samples, see resetSampling().
static volatile int average = 1500;

// Called by the timer for every sample.
static void takeSample(void *arg) {
    int sample = 0;
    adc_oneshot_read(adc1_handle, ADC1_GPIO32_CHANNEL, &sample);
    int64_t now = esp_timer_get_time();

    if (lastSample == -1) {
        firstTime = now;
    } else {
        // a crossing: the previous sample is on one side of the average
        // and this sample is on the other side
        if ((lastSample < average && sample >= average) ||
            (lastSample >= average && sample < average)) {
            crossings++;
        }
    }
    lastSample = sample;
    lastTime = now;
    sum += sample;
    count++;
}

void startSampling(int freq) {
    // ADC1 on GPIO32 (microphone OUT), "one shot" mode like in code examples 5
    adc_oneshot_unit_init_cfg_t init_config = {
        .unit_id = ADC_UNIT_1,
        .ulp_mode = ADC_ULP_MODE_DISABLE,
    };
    ESP_ERROR_CHECK(adc_oneshot_new_unit(&init_config, &adc1_handle));

    // 12 bits (0-4095), 11 dB attenuation so it can read up to about 3.1 V
    adc_oneshot_chan_cfg_t config = {
        .bitwidth = ADC_BITWIDTH_12,
        .atten = ADC_ATTEN_DB_11,
    };
    ESP_ERROR_CHECK(adc_oneshot_config_channel(adc1_handle, ADC1_GPIO32_CHANNEL, &config));

    resetSampling();

    // Software timer (esp_timer) that calls takeSample() freq times per second.
    // The minimum period is 50 us, so up to 20 kHz works.
    esp_timer_create_args_t args = {
        .callback = takeSample,
        .name = "sampler",
    };
    ESP_ERROR_CHECK(esp_timer_create(&args, &timer));
    ESP_ERROR_CHECK(esp_timer_start_periodic(timer, 1000000 / freq));
}

void stopSampling() {
    // stop the timer
    esp_timer_stop(timer);
    esp_timer_delete(timer);
    timer = NULL;
    // stop the ADC
    adc_oneshot_del_unit(adc1_handle);
    adc1_handle = NULL;
}

void resetSampling() {
    // Use the average of the last period as the middle line for the next one
    if (count > 0) {
        average = sum / count;
    }
    lastSample = -1;
    crossings = 0;
    sum = 0;
    count = 0;
}

float getFrequency() {
    float seconds = (lastTime - firstTime) / 1000000.0;
    if (seconds <= 0) {
        return 0;
    }
    // two crossings per period
    return crossings / (2 * seconds);
}
