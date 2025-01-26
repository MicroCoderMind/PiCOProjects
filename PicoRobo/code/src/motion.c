#include "../include/common.h"

void startMotors(void)
{
    uint level;
    MOTOR_RUNNING_CAPA = NORMAL_CAPA;
    pwm_set_wrap(MOTOR_L_SLICE,10);
    pwm_set_wrap(MOTOR_R_SLICE,10);
    for (level=0;level<=MOTOR_RUNNING_CAPA;level++)
    {
        updateMotorSpeed(level);
        sleep_ms(200);
    }
}

void stopMotors(void)
{
    int level;
    for (level=MOTOR_RUNNING_CAPA;level>=0;level--)
    {
        updateMotorSpeed(level);
        sendDataOverUART('b');
        sleep_ms(200);
    }
}

void EmergencyBrakes(void)
{
    updateMotorSpeed(MOTOR_OFF);
}

void updateMotorSpeed(int level)
{
    pwm_set_gpio_level(MOTOR_LF,level);
    pwm_set_gpio_level(MOTOR_LR,level);
    pwm_set_gpio_level(MOTOR_RF,level);
    pwm_set_gpio_level(MOTOR_RR,level);
}