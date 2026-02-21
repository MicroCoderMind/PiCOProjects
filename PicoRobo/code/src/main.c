#include "../include/common.h"

#undef DEBUG_START

int MOTOR_RUNNING_CAPA = 0;
volatile char MOTOR_DES_FUNC = '\0';
char MOTOR_CURR_FUNC = '\0';
volatile int DATAINBUFFER = OFF;
volatile int DATAINBUFFER_DEBUG = OFF;
int LED_STATUS = OFF;
int OP_MODE = MANUAL; // 0 for Auto, 1 for manual

/** Main function */
int main(void)
{
	initModule();
    operation();
}

void testMotorsPWMOnIN(void)
{
    // EN pins not used — jumpers handle enable
    // Configure FWD pins as PWM, BWD pins as GPIO LOW

    // --- Right Rear ---
    sendDataOverBT("PWM-IN: Right Rear (FWD=21, BWD=22)");
    sleep_ms(50);
    gpio_init(MOTOR_R_R_BWD);
    gpio_set_dir(MOTOR_R_R_BWD, GPIO_OUT);
    gpio_put(MOTOR_R_R_BWD, OFF);

    gpio_set_function(MOTOR_R_R_FWD, GPIO_FUNC_PWM);
    uint rr_slice = pwm_gpio_to_slice_num(MOTOR_R_R_FWD);
    uint rr_chan  = pwm_gpio_to_channel(MOTOR_R_R_FWD);
    pwm_set_clkdiv(rr_slice, MOTOR_PWM_CLKDIV);
    pwm_set_wrap(rr_slice, MOTOR_PWM_WRAP);
    pwm_set_chan_level(rr_slice, rr_chan, 700);
    pwm_set_enabled(rr_slice, true);
    sleep_ms(3000);
    pwm_set_chan_level(rr_slice, rr_chan, 0);
    gpio_init(MOTOR_R_R_FWD);
    gpio_set_dir(MOTOR_R_R_FWD, GPIO_OUT);
    gpio_put(MOTOR_R_R_FWD, OFF);
    sleep_ms(1000);

    // --- Right Front ---
    sendDataOverBT("PWM-IN: Right Front (FWD=19, BWD=20)");
    sleep_ms(50);
    gpio_init(MOTOR_R_F_BWD);
    gpio_set_dir(MOTOR_R_F_BWD, GPIO_OUT);
    gpio_put(MOTOR_R_F_BWD, OFF);

    gpio_set_function(MOTOR_R_F_FWD, GPIO_FUNC_PWM);
    uint rf_slice = pwm_gpio_to_slice_num(MOTOR_R_F_FWD);
    uint rf_chan  = pwm_gpio_to_channel(MOTOR_R_F_FWD);
    pwm_set_clkdiv(rf_slice, MOTOR_PWM_CLKDIV);
    pwm_set_wrap(rf_slice, MOTOR_PWM_WRAP);
    pwm_set_chan_level(rf_slice, rf_chan, 700);
    pwm_set_enabled(rf_slice, true);
    sleep_ms(3000);
    pwm_set_chan_level(rf_slice, rf_chan, 0);
    gpio_init(MOTOR_R_F_FWD);
    gpio_set_dir(MOTOR_R_F_FWD, GPIO_OUT);
    gpio_put(MOTOR_R_F_FWD, OFF);
    sleep_ms(1000);

    // --- Left Front ---
    sendDataOverBT("PWM-IN: Left Front (FWD=15, BWD=16)");
    sleep_ms(50);
    gpio_init(MOTOR_L_F_BWD);
    gpio_set_dir(MOTOR_L_F_BWD, GPIO_OUT);
    gpio_put(MOTOR_L_F_BWD, OFF);

    gpio_set_function(MOTOR_L_F_FWD, GPIO_FUNC_PWM);
    uint lf_slice = pwm_gpio_to_slice_num(MOTOR_L_F_FWD);
    uint lf_chan  = pwm_gpio_to_channel(MOTOR_L_F_FWD);
    pwm_set_clkdiv(lf_slice, MOTOR_PWM_CLKDIV);
    pwm_set_wrap(lf_slice, MOTOR_PWM_WRAP);
    pwm_set_chan_level(lf_slice, lf_chan, 700);
    pwm_set_enabled(lf_slice, true);
    sleep_ms(3000);
    pwm_set_chan_level(lf_slice, lf_chan, 0);
    gpio_init(MOTOR_L_F_FWD);
    gpio_set_dir(MOTOR_L_F_FWD, GPIO_OUT);
    gpio_put(MOTOR_L_F_FWD, OFF);
    sleep_ms(1000);

    // --- Left Rear ---
    sendDataOverBT("PWM-IN: Left Rear (FWD=17, BWD=18)");
    sleep_ms(50);
    gpio_init(MOTOR_L_R_BWD);
    gpio_set_dir(MOTOR_L_R_BWD, GPIO_OUT);
    gpio_put(MOTOR_L_R_BWD, OFF);

    gpio_set_function(MOTOR_L_R_FWD, GPIO_FUNC_PWM);
    uint lr_slice = pwm_gpio_to_slice_num(MOTOR_L_R_FWD);
    uint lr_chan  = pwm_gpio_to_channel(MOTOR_L_R_FWD);
    pwm_set_clkdiv(lr_slice, MOTOR_PWM_CLKDIV);
    pwm_set_wrap(lr_slice, MOTOR_PWM_WRAP);
    pwm_set_chan_level(lr_slice, lr_chan, 700);
    pwm_set_enabled(lr_slice, true);
    sleep_ms(3000);
    pwm_set_chan_level(lr_slice, lr_chan, 0);
    gpio_init(MOTOR_L_R_FWD);
    gpio_set_dir(MOTOR_L_R_FWD, GPIO_OUT);
    gpio_put(MOTOR_L_R_FWD, OFF);
    sleep_ms(1000);

    sendDataOverBT("PWM-IN test complete.");
}

/**
 * @brief Initialize the module
 */
// ...existing code...
void initModule(void)
{
    init();
    toggleLed(LED_PIN);
    sendDataOverBT("Ready to receive commands");
    while(MOTOR_DES_FUNC != 'i' && MOTOR_DES_FUNC != 'I');
    sendDataOverBT("Initialization in progress...Please wait");
    sleep_ms(100);
    testMotorsPWMOnIN();   // raw GPIO test — bypasses PWM entirely
    sleep_ms(100);
    blinkled(5, 100);
    sleep_ms(100);
    sendDataOverBT("Welcome to PICO ROBO");
    sleep_ms(50);
    sendDataOverBT("Default mode set to manual");
}
/**
 * @brief Operation mode for the robot
 */
void operation(void)
{
    MOTOR_DES_FUNC = '\0';
    toggleLed(LED_PIN);
    while(TRUE)
    {
        if (MOTOR_DES_FUNC == 'M' || MOTOR_DES_FUNC == 'm')
        {
            if (OP_MODE != MANUAL)
            {
                OP_MODE = MANUAL;
                MOTOR_DES_FUNC = '\0';
                sendDataOverBT("\nMode changed to Manual");
                blinkled(5,500);
                sleep_ms(1000);
            }
            else
            {
                sendDataOverBT("\nAlready in Manual Mode");
            }
        }
        else if (MOTOR_DES_FUNC == 'A' || MOTOR_DES_FUNC == 'a')
        {
            if (OP_MODE != AUTO)
            {
                OP_MODE = AUTO;
                MOTOR_DES_FUNC = '\0';
                sendDataOverBT("\nMode changed to Auto");
                blinkled(5,500);
            }
            else
            {
                sendDataOverBT("\nAlready in Auto Mode");
            }
        }
        if (OP_MODE == MANUAL)
        {
            manMode();
        }
        else if (OP_MODE == AUTO)
        {
            autoMode();
        }
        else
        {
            sendDataOverBT("\nInvalid mode, Mode reset to manual");
            blinkled(5,500);
            sleep_ms(1000);
            OP_MODE = MANUAL;
        }
    }
}