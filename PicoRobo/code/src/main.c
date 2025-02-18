#include "../include/common.h"

#undef DEBUG_START

int MOTOR_RUNNING_CAPA = 0;
volatile char MOTOR_DES_FUNC = '\0';
char MOTOR_CURR_FUNC = '\0';
volatile int DATAINBUFFER = OFF;
volatile int DATAINBUFFER_DEBUG = OFF;
int LED_STATUS = OFF;
char temp = '\0';

int main(void)
{
	initModule();
}

void initModule(void)
{
    initMisc();
    initPWM();
    initUart();
    initUartBT();
    blinkled(20,100);
    sendDataOverBT("\nWelcome to PICO ROBO, Hope you enjoy playing ;-)");
    while(TRUE)
    {
        if (DATAINBUFFER == ON && MOTOR_DES_FUNC != '\0')
        {
            if (MOTOR_DES_FUNC == 'f' || MOTOR_DES_FUNC == 'F')
            {
                toggleLed(LED_PIN, ON);
                startMotors();
                MOTOR_CURR_FUNC = 'F';
                sendDataOverBT("Forward");
            }
            else if (MOTOR_DES_FUNC == 'b' || MOTOR_DES_FUNC == 'B')
            {
                reverseMotors();
                MOTOR_CURR_FUNC = 'B';
                sendDataOverBT("Reverse");
            }
            else if (MOTOR_DES_FUNC == 's' || MOTOR_DES_FUNC == 'S')
            {
                stopMotors();
                MOTOR_CURR_FUNC = 'S';
                sendDataOverBT("Normal Stop");
            }
            else if (MOTOR_DES_FUNC == 'r' || MOTOR_DES_FUNC == 'R')
            {
                turnRight();
                MOTOR_CURR_FUNC = 'R';
                sendDataOverBT("Turn Right");
            }
            else if (MOTOR_DES_FUNC == 'l' || MOTOR_DES_FUNC == 'L')
            {
                turnLeft();
                MOTOR_CURR_FUNC = 'L';
                sendDataOverBT("Turn Left");
            }
            else if (MOTOR_DES_FUNC == 'e' || MOTOR_DES_FUNC == 'E')
            {
                emergencyBrakes();
                MOTOR_CURR_FUNC = 'S';
                sendDataOverBT("Emergency Stop");
            }
            else if (MOTOR_DES_FUNC == '-')
            {
                decreaseMotorSpeed();
            }
            else if (MOTOR_DES_FUNC == '+')
            {
                increaseMotorSpeed();
            }
            else
            {
                sendDataOverBT("Unknown command\n\r");
            }
            DATAINBUFFER = OFF;
            MOTOR_DES_FUNC = '\0';
        }
        sleep_ms(50);
    }
}