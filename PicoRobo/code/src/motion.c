#include "../include/common.h"

/**
 * @brief Manual mode for motor control
 */
void manMode(void)
{
    if (DATAINBUFFER == ON && MOTOR_DES_FUNC != '\0')
    {
        if (MOTOR_DES_FUNC == 'f' || MOTOR_DES_FUNC == 'F')
        {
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
        else if (MOTOR_DES_FUNC == 'h' || MOTOR_DES_FUNC == 'H')
        {
            sendDataOverBT("Help: f/F - Forward, \n b/B - Backward, \n s/S - Stop, \n r/R - Turn Right, \n l/L - Turn Left, \n e/E - Emergency Stop, \n + - Increase Speed, \n - - Decrease Speed");
        }
        else if (MOTOR_DES_FUNC == 'i' || MOTOR_DES_FUNC == 'I')
        {
            increaseMotorSpeed();
        }
        else if (MOTOR_DES_FUNC == 'a' || MOTOR_DES_FUNC == 'A')
        {
            OP_MODE = AUTO;
            sendDataOverBT("Mode changed to Auto");
        }
        else if (MOTOR_DES_FUNC == 'm' || MOTOR_DES_FUNC == 'M')
        {
            OP_MODE = MANUAL;
            sendDataOverBT("Mode changed to Manual");
        }
        else
        {
            sendDataOverBT("Unknown command, Stopping motors for safety\n\r");
            OP_MODE = 255; // Set to an invalid mode to indicate error
            emergencyBrakes();
            MOTOR_CURR_FUNC = 'S';
            sendDataOverBT("Emergency Stop");
        }
        DATAINBUFFER = OFF;
        MOTOR_DES_FUNC = '\0';
    }
    else
    {
        //do nothing
    }
    sleep_ms(50);
}

/**
 * @brief Auto mode for motor control
 */
void autoMode(void)
{
}