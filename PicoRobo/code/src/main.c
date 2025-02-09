#include "../include/common.h"

#undef DEBUG_START

uint MOTOR_RUNNING_CAPA = 0;
<<<<<<< Updated upstream
=======
volatile char MOTOR_DES_FUNC = '\0';
char MOTOR_CURR_FUNC = '\0';
volatile int DATAINBUFFER = OFF;
int LED_STATUS = OFF;
char temp = '\0';
>>>>>>> Stashed changes

int main(void)
{
	initModule();
}

void initModule(void)
{
    initMisc();
    initPWM();
    initUart();
<<<<<<< Updated upstream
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
=======
    initUartBT();
    gpio_put(LED_PIN, ON);
    sleep_ms(5000);
    gpio_put(LED_PIN, OFF);
    sendDataOverBT("\nWelcome to PICO ROBO, Hope you enjoy playing ;-)");
    while(TRUE)
    {
        if (DATAINBUFFER == ON && MOTOR_DES_FUNC != '\0')
        {
            if (MOTOR_DES_FUNC == 'f' || MOTOR_DES_FUNC == 'F')
            {
                startMotors();
                gpio_put(LED_PIN, ON);
                MOTOR_CURR_FUNC = 'F';
                sendDataOverBT("Success");
            }
            else if (MOTOR_DES_FUNC == 'b' || MOTOR_DES_FUNC == 'B')
            {
                reverseMotors();
                MOTOR_CURR_FUNC = 'B';
                sendDataOverBT("Success");
            }
            else if (MOTOR_DES_FUNC == 's' || MOTOR_DES_FUNC == 'S')
            {
                stopMotors();
                gpio_put(LED_PIN, OFF);
                MOTOR_CURR_FUNC = 'S';
                sendDataOverBT("Success");
            }
            else if (MOTOR_DES_FUNC == 'r' || MOTOR_DES_FUNC == 'R')
            {
                turnRight();
                MOTOR_CURR_FUNC = 'R';
                sendDataOverBT("Success");
            }
            else if (MOTOR_DES_FUNC == 'l' || MOTOR_DES_FUNC == 'L')
            {
                turnLeft();
                MOTOR_CURR_FUNC = 'L';
                sendDataOverBT("Success");
            }
            else if (MOTOR_DES_FUNC == 'e' || MOTOR_DES_FUNC == 'E')
            {
                emergencyBrakes();
                MOTOR_CURR_FUNC = 'S';
                sendDataOverBT("Success");
            }
            else
            {
                sendDataOverBT("Unknown command, Try Again!!\n");
                sendDataOverBT("Failed");
            }
            DATAINBUFFER == OFF;
            MOTOR_DES_FUNC = '\0';
        }
        sleep_ms(50);
>>>>>>> Stashed changes
    }
}