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

/**
 * @brief Initialize the module
 */
void initModule(void)
{
    init();
    while(MOTOR_DES_FUNC != 'i' || MOTOR_DES_FUNC != 'I');
    blinkled(20,100);
    sendDataOverBT("\nWelcome to PICO ROBO, Hope you enjoy playing ;-)");
    sendDataOverUART("\nWelcome to PICO ROBO, Hope you enjoy playing ;-)");
    sendDataOverBT("\nDefault mode set to manual");
}

/**
 * @brief Operation mode for the robot
 */
void operation(void)
{
    toggleLed(LED_PIN);
    while(TRUE)
    {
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