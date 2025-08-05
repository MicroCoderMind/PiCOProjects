#include "../include/common.h"

/**
 * @brief Blink LED
 * @param times Number of times to blink
 * @param delayms Delay between blinks in milliseconds
 */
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

/**
 * @brief Toggle LED state
 *
 * @param ledpin
 * @param status
 */
void toggleLed(int ledpin)
{
    if(gpio_get(LED_PIN))
    {
        gpio_put(ledpin, OFF);
    }
    else
    {
        gpio_put(ledpin, ON);
    }
}