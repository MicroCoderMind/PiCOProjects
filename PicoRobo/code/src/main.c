#include "../include/common.h"

#undef DEBUG_START

const uint LED_PIN = 25;


int main(void)
{
	initModule();
}

void initModule(void)
{
    int slice, channel;
	stdio_init_all();
	gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);
    gpio_set_function(22, GPIO_FUNC_PWM);
    slice = pwm_gpio_to_slice_num(22);
    channel = pwm_gpio_to_channel(22);
while(1)
{
    sendDataOverUART(slice);
    sendDataOverUART(channel);
}
	initUart();
	initUartDebug();
}
