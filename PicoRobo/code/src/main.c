#include "../include/common.h"

#undef DEBUG_START

const uint LED_PIN = 25;


int main(void)
{
	initModule();
}

void initModule(void)
{
    uint slice, channel,i=0,j=0;
	stdio_init_all();
	gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);
    gpio_set_function(25, GPIO_FUNC_PWM);
    slice = pwm_gpio_to_slice_num(25);
    channel = pwm_gpio_to_channel(25);
pwm_set_enabled(slice,1);
while(1)
{
if (i%2 == 0)
{
pwm_set_wrap(slice,10);
for (j=0;j<10;j++)
{
pwm_set_gpio_level(25,j);
sleep_ms(70);
}
}
else
{
pwm_set_wrap(slice,10);
for (j=10;j>0;j--)
{
pwm_set_gpio_level(25,j);
sleep_ms(70);
}
}
i++;
}
}