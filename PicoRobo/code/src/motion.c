#include "../include/common.h"

void startMotors(void)
{
    uint level;
    if (MOTOR_CURR_FUNC != 'F')
    {
        stopMotors();
        MOTOR_RUNNING_CAPA = NORMAL_CAPA;
        gpio_put(MOTOR_R_FWD,ON);
        gpio_put(MOTOR_L_FWD,ON);
        gpio_put(MOTOR_L_BWD,OFF);
        gpio_put(MOTOR_R_BWD,OFF);
        for (level=0;level<=MOTOR_RUNNING_CAPA;level++)
        {
            updateMotorSpeed(level);
        }
    }
    else
    {
        sendDataOverBT("Already Moving Forward\n\r");
    }
}

void stopMotors(void)
{
    int level;
    if (MOTOR_CURR_FUNC != 'S')
    {
        for (level=MOTOR_RUNNING_CAPA;level>=0;level--)
        {
            updateMotorSpeed(level);
        }
        gpio_put(MOTOR_L_FWD,OFF);
        gpio_put(MOTOR_L_BWD,OFF);
        gpio_put(MOTOR_R_FWD,OFF);
        gpio_put(MOTOR_R_BWD,OFF);
        MOTOR_RUNNING_CAPA = MOTOR_OFF;
    }
    else
    {
        sendDataOverBT("Already Stopped\n\r");
    }
}

void turnRight(void)
{
    uint level;
    if (MOTOR_CURR_FUNC != 'R')
    {
        stopMotors();
        MOTOR_RUNNING_CAPA = NORMAL_CAPA;
        gpio_put(MOTOR_L_FWD,ON);
        gpio_put(MOTOR_L_BWD,OFF);
        gpio_put(MOTOR_R_FWD,OFF);
        gpio_put(MOTOR_R_BWD,ON);
        for (level=0;level<=MOTOR_RUNNING_CAPA;level++)
        {
            updateMotorSpeed(level);
        }
    }
    else
    {
        sendDataOverBT("Already Turning Right\n\r");
    }
}

void turnLeft(void)
{
    uint level;
    if (MOTOR_CURR_FUNC != 'L')
    {
        stopMotors();
        MOTOR_RUNNING_CAPA = NORMAL_CAPA;
        gpio_put(MOTOR_L_FWD,OFF);
        gpio_put(MOTOR_L_BWD,ON);
        gpio_put(MOTOR_R_FWD,ON);
        gpio_put(MOTOR_R_BWD,OFF);
        for (level=0;level<=MOTOR_RUNNING_CAPA;level++)
        {
            updateMotorSpeed(level);
        }
    }
    else
    {
        sendDataOverBT("Already Turning Left\n\r");
    }
}

void reverseMotors(void)
{
    uint level;
    if (MOTOR_CURR_FUNC != 'B')
    {
        stopMotors();
        MOTOR_RUNNING_CAPA = NORMAL_CAPA;
        gpio_put(MOTOR_L_FWD,OFF);
        gpio_put(MOTOR_L_BWD,ON);
        gpio_put(MOTOR_R_FWD,OFF);
        gpio_put(MOTOR_R_BWD,ON);
        for (level=0;level<=MOTOR_RUNNING_CAPA;level++)
        {
            updateMotorSpeed(level);
        }
    }
    else
    {
        sendDataOverBT("Already Moving Backward\n\r");
    }
}

void emergencyBrakes(void)
{
    if (MOTOR_CURR_FUNC != 'S')
    {
        updateMotorSpeed(MOTOR_OFF);
        gpio_put(MOTOR_L_FWD,OFF);
        gpio_put(MOTOR_L_BWD,OFF);
        gpio_put(MOTOR_R_FWD,OFF);
        gpio_put(MOTOR_R_BWD,OFF);
        MOTOR_RUNNING_CAPA = MOTOR_OFF;
    }
    else
    {
        sendDataOverBT("Already Stopped\n\r");
    }
}

void updateMotorSpeed(int level)
{
    pwm_set_chan_level(MOTOR_L_SLICE, MOTOR_L_CHANNEL, level);
    pwm_set_chan_level(MOTOR_R_SLICE, MOTOR_R_CHANNEL, level);
    pwm_set_chan_level(LED_SLICE, LED_CHANNEL, level);
    sleep_ms(100);
}