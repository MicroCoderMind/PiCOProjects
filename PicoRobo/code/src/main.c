#include "../include/common.h"

#undef DEBUG_START

int MOTOR_RUNNING_CAPA = 0;
volatile char MOTOR_DES_FUNC = '\0';
char MOTOR_CURR_FUNC = '\0';
volatile int DATAINBUFFER = OFF;
volatile int DATAINBUFFER_DEBUG = OFF;
int LED_STATUS = OFF;
int OP_MODE = MANUAL; // 0 for Auto, 1 for manual
int ObDetectedFront = OFF;
int ObDetectedRear = OFF;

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
    gpio_put(MOTOR_R_R_FWD,ON);
    gpio_put(MOTOR_R_R_BWD,OFF);
    updateMotorSpeed(NORMAL_CAPA);
    sleep_ms(1000);
    stopMotors();

    // --- Right Front ---
    sendDataOverBT("PWM-IN: Right Front (FWD=19, BWD=20)");
    sleep_ms(50);
    gpio_put(MOTOR_R_F_FWD,ON);
    gpio_put(MOTOR_R_F_BWD,OFF);
    updateMotorSpeed(NORMAL_CAPA);
    sleep_ms(1000);
    stopMotors();

    // --- Left Rear ---
    sendDataOverBT("PWM-IN: Left Rear (FWD=17, BWD=18)");
    sleep_ms(50);
    gpio_put(MOTOR_L_R_FWD,ON);
    gpio_put(MOTOR_L_R_BWD,OFF);
    updateMotorSpeed(NORMAL_CAPA);
    sleep_ms(1000);
    stopMotors();

    // --- Left Front ---
    sendDataOverBT("PWM-IN: Left Front (FWD=15, BWD=16)");
    sleep_ms(50);
    gpio_put(MOTOR_L_F_FWD,ON);
    gpio_put(MOTOR_L_F_BWD,OFF);
    updateMotorSpeed(NORMAL_CAPA);
    sleep_ms(1000);
    stopMotors();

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
    testMotorsPWMOnIN();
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