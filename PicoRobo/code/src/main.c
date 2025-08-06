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
    sendDataOverBT("Ready to receive commands");
    while(MOTOR_DES_FUNC != 'i' && MOTOR_DES_FUNC != 'I');
    sendDataOverBT("Initialization in progress...Please wait");
    blinkled(20,100);
    sendDataOverBT("Welcome to PICO ROBO, Hope you enjoy playing ;-)");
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