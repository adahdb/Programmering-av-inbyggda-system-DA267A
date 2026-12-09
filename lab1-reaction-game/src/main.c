#include <stdio.h>
#include <esp_task_wdt.h>
#include "pins.h"
#include "random.h"

#define MIN_WAIT_MS 3000
#define MAX_WAIT_MS 5000

/*
  Waits for "millis" milliseconds without upsetting the watchdog timer
*/
void waitMs(unsigned int millis)
{
    TickType_t delay = millis / portTICK_PERIOD_MS;
    vTaskDelay(delay);
}

/*
  Blinks LED A and/or LED B "times" times, "ms" milliseconds on and off.
*/
void flashLEDs(uint8_t a, uint8_t b, int times, int ms)
{
    for (int i = 0; i < times; i++)
    {
        setLEDA(a);
        setLEDB(b);
        waitMs(ms);
        setLEDA(0);
        setLEDB(0);
        waitMs(ms);
    }
}

void app_main()
{
    initPins();

    while (1)
    {
        // signal that the game is about to start
        flashLEDs(1, 1, 3, 250);

        // both LEDs off and wait a random time between 3 and 5 seconds
        setLEDA(0);
        setLEDB(0);
        int r = getRandommsecs(MIN_WAIT_MS, MAX_WAIT_MS);
        printf("Waiting %d ms\n", r);
        waitMs(r);

        // both LEDs on, first to press wins
        setLEDA(1);
        setLEDB(1);

        uint8_t winner = 0;
        while (!winner)
        {
            if (isButtonAPressed())
            {
                winner = 1;
            }
            else if (isButtonBPressed())
            {
                winner = 2;
            }
            waitMs(10); // let other tasks run, keeps the watchdog quiet
        }

        // blink the winner's LED
        setLEDA(0);
        setLEDB(0);
        printf("Player %c wins!\n", winner == 1 ? 'A' : 'B');
        if (winner == 1)
        {
            flashLEDs(1, 0, 5, 200);
        }
        else
        {
            flashLEDs(0, 1, 5, 200);
        }

        // short pause before the next round
        waitMs(2000);
    }
}
