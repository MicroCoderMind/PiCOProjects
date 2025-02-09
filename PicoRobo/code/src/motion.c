#include "../include/common.h"

void startMotors(void)
{
    uint level;
    if (MOTOR_CURR_FUNC != 'F')
    {
<<<<<<< Updated upstream
        updateMotorSpeed(level);
        sleep_ms(200);
=======
        stopMotors();
        MOTOR_RUNNING_CAPA = NORMAL_CAPA;
        pwm_set_wrap(MOTOR_L_SLICE,10);
        pwm_set_wrap(MOTOR_R_SLICE,10);
        gpio_put(MOTOR_R_FWD,ON);
        gpio_put(MOTOR_L_FWD,ON);
        gpio_put(MOTOR_L_BWD,OFF);
        gpio_put(MOTOR_R_BWD,OFF);
        for (level=0;level<=MOTOR_RUNNING_CAPA;level++)
        {
            updateMotorSpeed(level,level);
        }
    }
    else
    {
        //Do nothing, Motors are already running in forward direction
>>>>>>> Stashed changes
    }
}

void stopMotors(void)
{
    int level;
    for (level=MOTOR_RUNNING_CAPA;level>=0;level--)
    {
<<<<<<< Updated upstream
        updateMotorSpeed(level);
        sendDataOverUART('b');
        sleep_ms(200);
=======
        updateMotorSpeed(level, level);
    }
    gpio_put(MOTOR_L_FWD,OFF);
    gpio_put(MOTOR_L_BWD,OFF);
    gpio_put(MOTOR_R_FWD,OFF);
    gpio_put(MOTOR_R_BWD,OFF);
    MOTOR_RUNNING_CAPA = MOTOR_OFF;
}

void turnRight(void)
{
    uint level;
    if (MOTOR_CURR_FUNC != 'R')
    {
        stopMotors();
        emergencyBrakes();
        MOTOR_RUNNING_CAPA = NORMAL_CAPA;
        pwm_set_wrap(MOTOR_L_SLICE,10);
        pwm_set_wrap(MOTOR_R_SLICE,10);
        gpio_put(MOTOR_L_FWD,ON);
        gpio_put(MOTOR_L_BWD,OFF);
        gpio_put(MOTOR_R_FWD,OFF);
        gpio_put(MOTOR_R_BWD,ON);
        for (level=0;level<=MOTOR_RUNNING_CAPA;level++)
        {
            updateMotorSpeed(level,level);
        }
    }
    else
    {
        //Do nothing, Motors are already turning in right direction
    }
}

void turnLeft(void)
{
    uint level;
    if (MOTOR_CURR_FUNC != 'L')
    {
        stopMotors();
        emergencyBrakes();
        MOTOR_RUNNING_CAPA = NORMAL_CAPA;
        pwm_set_wrap(MOTOR_L_SLICE,10);
        pwm_set_wrap(MOTOR_R_SLICE,10);
        gpio_put(MOTOR_L_FWD,OFF);
        gpio_put(MOTOR_L_BWD,ON);
        gpio_put(MOTOR_R_FWD,ON);
        gpio_put(MOTOR_R_BWD,OFF);
        for (level=0;level<=MOTOR_RUNNING_CAPA;level++)
        {
            updateMotorSpeed(level,level);
        }
    }
    else
    {
        //Do nothing, Motors are already turning in left direction
    }
}

void reverseMotors(void)
{
    uint level;
    if (MOTOR_CURR_FUNC != 'B')
    {
        stopMotors();
        MOTOR_RUNNING_CAPA = NORMAL_CAPA;
        pwm_set_wrap(MOTOR_L_SLICE,10);
        pwm_set_wrap(MOTOR_R_SLICE,10);
        gpio_put(MOTOR_L_FWD,OFF);
        gpio_put(MOTOR_L_BWD,ON);
        gpio_put(MOTOR_R_FWD,OFF);
        gpio_put(MOTOR_R_BWD,ON);
        for (level=0;level<=MOTOR_RUNNING_CAPA;level++)
        {
            updateMotorSpeed(level,level);
        }
    }
    else
    {
        //Do nothing, Motors are already running in reverse direction
>>>>>>> Stashed changes
    }
}

void emergencyBrakes(void)
{
<<<<<<< Updated upstream
    updateMotorSpeed(MOTOR_OFF);
=======
    updateMotorSpeed(MOTOR_OFF,MOTOR_OFF);
    gpio_put(MOTOR_L_FWD,OFF);
    gpio_put(MOTOR_L_BWD,OFF);
    gpio_put(MOTOR_R_FWD,OFF);
    gpio_put(MOTOR_R_BWD,OFF);
    MOTOR_RUNNING_CAPA = MOTOR_OFF;
>>>>>>> Stashed changes
}

void updateMotorSpeed(int level)
{
<<<<<<< Updated upstream
    pwm_set_gpio_level(MOTOR_LF,level);
    pwm_set_gpio_level(MOTOR_LR,level);
    pwm_set_gpio_level(MOTOR_RF,level);
    pwm_set_gpio_level(MOTOR_RR,level);
=======
    pwm_set_gpio_level(MOTOR_L_EN,levelL);
    pwm_set_gpio_level(MOTOR_R_EN,levelR);
    sleep_ms(200);
>>>>>>> Stashed changes
}