#include "../include/common.h"

/**
 * @brief Start the motors
 */
void startMotors(void)
{
    uint level;
    if (MOTOR_CURR_FUNC != 'F')
    {
        stopMotors();
        gpio_put(MOTOR_R_F_FWD,ON);
        gpio_put(MOTOR_R_F_BWD,OFF);
        gpio_put(MOTOR_R_R_FWD,ON);
        gpio_put(MOTOR_R_R_BWD,OFF);
        gpio_put(MOTOR_L_F_FWD,ON);
        gpio_put(MOTOR_L_F_BWD,OFF);
        gpio_put(MOTOR_L_R_FWD,ON);
        gpio_put(MOTOR_L_R_BWD,OFF);
        for (level=0;level<=NORMAL_CAPA;)
        {
            updateMotorSpeed(level);
            MOTOR_RUNNING_CAPA++;
            level+=100;
            sleep_ms(20);
        }
        sendDataOverBT("Moving Forward\n\r");
    }
    else
    {
        sendDataOverBT("Already Moving Forward\n\r");
    }
}

/**
 * @brief Reverse the motors
 */
void reverseMotors(void)
{
    uint level;
    if (MOTOR_CURR_FUNC != 'B')
    {
        stopMotors();
        gpio_put(MOTOR_L_F_FWD,OFF);
        gpio_put(MOTOR_L_F_BWD,ON);
        gpio_put(MOTOR_L_R_FWD,OFF);
        gpio_put(MOTOR_L_R_BWD,ON);
        gpio_put(MOTOR_R_F_FWD,OFF);
        gpio_put(MOTOR_R_F_BWD,ON);
        gpio_put(MOTOR_R_R_FWD,OFF);
        gpio_put(MOTOR_R_R_BWD,ON);
        for (level=0;level<=NORMAL_CAPA;)
        {
            updateMotorSpeed(level);
            MOTOR_RUNNING_CAPA++;
            level+=100;
            sleep_ms(20);
        }
        sendDataOverBT("Moving Backward\n\r");
    }
    else
    {
        sendDataOverBT("Already Moving Backward\n\r");
    }
}

/**
 * @brief Stop the motors
 */
void stopMotors(void)
{
    int level;
    if (MOTOR_CURR_FUNC != 'S')
    {
        for (level=MOTOR_RUNNING_CAPA;level>=0;level--)
        {
            updateMotorSpeed(level);
            sleep_ms(100);
        }
        gpio_put(MOTOR_L_F_FWD,OFF);
        gpio_put(MOTOR_L_F_BWD,OFF);
        gpio_put(MOTOR_L_R_FWD,OFF);
        gpio_put(MOTOR_L_R_BWD,OFF);
        gpio_put(MOTOR_R_F_FWD,OFF);
        gpio_put(MOTOR_R_F_BWD,OFF);
        gpio_put(MOTOR_R_R_FWD,OFF);
        gpio_put(MOTOR_R_R_BWD,OFF);
        MOTOR_RUNNING_CAPA = MOTOR_OFF;
        sendDataOverBT("Motors Stopped\n\r");
    }
    else
    {
        sendDataOverBT("Already Stopped\n\r");
    }
}

/**
 * @brief Turn the robot right
 */
void turnRight(void)
{
    uint level;
    if (MOTOR_CURR_FUNC != 'R')
    {
        stopMotors();
        gpio_put(MOTOR_L_F_FWD,ON);
        gpio_put(MOTOR_L_F_BWD,OFF);
        gpio_put(MOTOR_L_R_FWD,ON);
        gpio_put(MOTOR_L_R_BWD,OFF);
        gpio_put(MOTOR_R_F_FWD,OFF);
        gpio_put(MOTOR_R_F_BWD,ON);
        gpio_put(MOTOR_R_R_FWD,OFF);
        gpio_put(MOTOR_R_R_BWD,ON);
        for (level=0;level<=NORMAL_CAPA;)
        {
            updateMotorSpeed(level);
            MOTOR_RUNNING_CAPA++;
            level+=100;
            sleep_ms(20);
        }
        sendDataOverBT("Turning Right\n\r");
    }
    else
    {
        sendDataOverBT("Already Turning Right\n\r");
    }
}

/**
 * @brief Turn the robot left
 */
void turnLeft(void)
{
    uint level;
    if (MOTOR_CURR_FUNC != 'L')
    {
        stopMotors();
        gpio_put(MOTOR_L_F_FWD,OFF);
        gpio_put(MOTOR_L_F_BWD,ON);
        gpio_put(MOTOR_L_R_FWD,OFF);
        gpio_put(MOTOR_L_R_BWD,ON);
        gpio_put(MOTOR_R_F_FWD,ON);
        gpio_put(MOTOR_R_F_BWD,OFF);
        gpio_put(MOTOR_R_R_FWD,ON);
        gpio_put(MOTOR_R_R_BWD,OFF);
        for (level=0;level<=NORMAL_CAPA;)
        {
            updateMotorSpeed(level);
            MOTOR_RUNNING_CAPA++;
            level+=100;
            sleep_ms(20);
        }
        sendDataOverBT("Turning Left\n\r");
    }
    else
    {
        sendDataOverBT("Already Turning Left\n\r");
    }
}

/**
 * @brief Emergency brakes for the robot
 */
void emergencyBrakes(void)
{
    if (MOTOR_CURR_FUNC != 'S')
    {
        updateMotorSpeed(MOTOR_OFF);
        gpio_put(MOTOR_L_F_FWD,OFF);
        gpio_put(MOTOR_L_F_BWD,OFF);
        gpio_put(MOTOR_L_R_FWD,OFF);
        gpio_put(MOTOR_L_R_BWD,OFF);
        gpio_put(MOTOR_R_F_FWD,OFF);
        gpio_put(MOTOR_R_F_BWD,OFF);
        gpio_put(MOTOR_R_R_FWD,OFF);
        gpio_put(MOTOR_R_R_BWD,OFF);
        MOTOR_RUNNING_CAPA = MOTOR_OFF;
        sendDataOverBT("Emergency Brakes Applied");
    }
    else
    {
        sendDataOverBT("Already Stopped");
    }
}

/**
 * @brief Update the motor speed
 * @param level Speed level to set the motors to
 */
void updateMotorSpeed(int level)
{
    if (level < 0) level = 0;
    if (level > MOTOR_PWM_WRAP) level = MOTOR_PWM_WRAP;
    pwm_set_chan_level(MOTOR_L_F_SLICE, MOTOR_L_F_CHANNEL, level);
    pwm_set_chan_level(MOTOR_L_R_SLICE, MOTOR_L_R_CHANNEL, level);
    pwm_set_chan_level(MOTOR_R_F_SLICE, MOTOR_R_F_CHANNEL, level);
    pwm_set_chan_level(MOTOR_R_R_SLICE, MOTOR_R_R_CHANNEL, level);
    sleep_ms(100);
}

/**
 * @brief Decrease the motor speed
 */
void decreaseMotorSpeed(void)
{
    --MOTOR_RUNNING_CAPA;
    if (MOTOR_RUNNING_CAPA <= 5)
    {
        if (MOTOR_CURR_FUNC != 'S')
        {
            MOTOR_RUNNING_CAPA = 0;
            stopMotors();
            MOTOR_CURR_FUNC = 'S';
            sendDataOverBT("Reached minimum speed!!");
        }
        else
        {
            stopMotors();
        }
    }
    else
    {
        updateMotorSpeed(MOTOR_RUNNING_CAPA*100);
        sendDataOverBT("Speed Updated --!!");
    }
}

/**
 * @brief Increase the motor speed
 */
void increaseMotorSpeed(void)
{
    ++MOTOR_RUNNING_CAPA;
    if (MOTOR_RUNNING_CAPA != FULL_CAPA)
    {
        if (MOTOR_RUNNING_CAPA >= FULL_CAPA)
        {
            MOTOR_RUNNING_CAPA = FULL_CAPA;
            sendDataOverBT("Reached maximum speed!!");
        }
        else
        {
            updateMotorSpeed(MOTOR_RUNNING_CAPA*100);
            sendDataOverBT("Speed Updated ++!!");
        }
    }
    else
    {
        updateMotorSpeed(MOTOR_RUNNING_CAPA*100);
        sendDataOverBT("Reached maximum speed!!");
    }
}