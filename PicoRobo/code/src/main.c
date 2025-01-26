#include "../include/common.h"

#undef DEBUG_START

const uint LED_PIN = 25;
uint MOTOR_RUNNING_CAPA = 0;

int main(void)
{
	initModule();
}

void initModule(void)
{
    initPWM();
    initUart();
    initUartDebug();
	gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);
    gpio_put(LED_PIN, 1);
    while(1)
    {
        startMotors();
        sleep_ms(3000);
        stopMotors();
        sleep_ms(3000);
        startMotors();
        sleep_ms(3000);
        EmergencyBrakes();
        sleep_ms(3000);
    }
}