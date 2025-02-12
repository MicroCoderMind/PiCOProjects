#include "../include/common.h"

void blinkled(int times, int delayms)
{
    uint i;
    for (i=0;i<times;i++)
    {
        gpio_put(LED_PIN, ON);
        sleep_ms(delayms);
        gpio_put(LED_PIN, OFF);
        sleep_ms(delayms);
    }
}

void toggleLed(int ledpin, int status)
{
    gpio_put(ledpin, status);
}