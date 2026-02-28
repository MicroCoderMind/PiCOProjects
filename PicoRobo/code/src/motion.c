#include "../include/common.h"

/**
 * @brief Manual mode for motor control
 */
void manMode(void)
{
    char temp[1];
    if (DATAINBUFFER == ON && MOTOR_DES_FUNC != '\0')
    {
        if (MOTOR_DES_FUNC == 'f' || MOTOR_DES_FUNC == 'F')
        {
            startMotors();
            MOTOR_CURR_FUNC = 'F';
        }
        else if (MOTOR_DES_FUNC == 'b' || MOTOR_DES_FUNC == 'B')
        {
            reverseMotors();
            MOTOR_CURR_FUNC = 'B';
        }
        else if (MOTOR_DES_FUNC == 's' || MOTOR_DES_FUNC == 'S')
        {
            stopMotors();
            MOTOR_CURR_FUNC = 'S';
        }
        else if (MOTOR_DES_FUNC == 'r' || MOTOR_DES_FUNC == 'R')
        {
            turnRight();
            MOTOR_CURR_FUNC = 'R';
        }
        else if (MOTOR_DES_FUNC == 'l' || MOTOR_DES_FUNC == 'L')
        {
            turnLeft();
            MOTOR_CURR_FUNC = 'L';
        }
        else if (MOTOR_DES_FUNC == 'e' || MOTOR_DES_FUNC == 'E')
        {
            emergencyBrakes();
            MOTOR_CURR_FUNC = 'S';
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
            char mode[10];
            if (OP_MODE == MANUAL)
            {
                strcpy(mode, "Manual");
            }
            else
            {
                strcpy(mode, "Auto");
            }
            sendDataOverBT("Current Speed: ");
            sendDataOverBTwithINTConversion(MOTOR_RUNNING_CAPA);
            sendDataOverBT("Motor Mode: ");
            sendDataOverBT(mode);
            sendDataOverBT("Motor Status: ");
            if (MOTOR_CURR_FUNC == 'S')
            {
                sendDataOverBT("Stopped");
            }
            else if (MOTOR_CURR_FUNC == 'F')
            {
                sendDataOverBT("Forward");
            }
            else if (MOTOR_CURR_FUNC == 'B')
            {
                sendDataOverBT("Backward");
            }
            else if (MOTOR_CURR_FUNC == 'L')
            {
                sendDataOverBT("Left");
            }
            else if (MOTOR_CURR_FUNC == 'R')
            {
                sendDataOverBT("Right");
            }
            else
            {
                sendDataOverBT("Unknown");
            }
            sendDataOverBT("Motor Running Capacity: ");
            sendDataOverBTwithINTConversion(MOTOR_RUNNING_CAPA);
        }
        else
        {
            sendDataOverBT("Unknown command, Stopping motors for safety\n\r");
            emergencyBrakes();
            MOTOR_CURR_FUNC = 'S';
            sendDataOverBT("Emergency Stop");
            temp[0] = MOTOR_DES_FUNC;
            sendDataOverUART(temp);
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
    float distance_cm;
    while(MOTOR_DES_FUNC != 'M' && MOTOR_DES_FUNC != 'm')
    {
        // @brief Check for obstacles using IR sensors
        if (gpio_get(IR_SENSOR_FC) == 0 || gpio_get(IR_SENSOR_FLC) == 0 || gpio_get(IR_SENSOR_FRC) == 0) { // Assuming active-low output for obstacle detection
            gpio_put(LED_PIN, ON);
            emergencyBrakes();
            MOTOR_CURR_FUNC = 'S';
            sendDataOverBTwithINTConversion(0);
            ObDetectedFront = ON;
            //sendDataOverUART("Obstacle detected in front, Stopping motors");
        }
        else
        {
            gpio_put(LED_PIN, OFF);
            ObDetectedFront = OFF;
        }
        if (gpio_get(IR_SENSOR_RC) == 0 || gpio_get(IR_SENSOR_RLC) == 0 || gpio_get(IR_SENSOR_RRC) == 0) {
            gpio_put(LED_PIN, ON);
            emergencyBrakes();
            MOTOR_CURR_FUNC = 'S';
            sendDataOverBTwithINTConversion(0);
            ObDetectedRear = ON;
            //sendDataOverUART("Obstacle detected at rear, Stopping motors");
        }
        else
        {
            //gpio_put(LED_PIN, OFF);
            ObDetectedRear = OFF;
        }
        if (ObDetectedFront == OFF && ObDetectedRear == OFF && MOTOR_CURR_FUNC == 'S')
        {
            gpio_put(LED_PIN, OFF);
            startMotors();
            MOTOR_CURR_FUNC = 'F';
        }
        sleep_ms(100); // Small delay
       // Trigger the sensor
       /*
        gpio_put(USS_SENSOR_TRIG_RC, ON);
        sleep_us(10);
        gpio_put(USS_SENSOR_TRIG_RC, OFF);

        // Measure pulse duration
        uint32_t start_time = 0;
        uint32_t end_time = 0;

        while (gpio_get(USS_SENSOR_EDGE_RC) == OFF) {
            // Wait for ECHO to go high
        }
        start_time = time_us_32();

        while (gpio_get(USS_SENSOR_EDGE_RC) == ON) {
            // Wait for ECHO to go low
        }
        end_time = time_us_32();

        uint32_t pulse_duration = end_time - start_time;

        // Calculate distance
        //Distance (cm) = (Pulse Duration (microseconds) * Speed of Sound (cm/us)) / 2 (Devided by 2 is done so that we can get one way distance)
        distance_cm = ((float)pulse_duration * 0.0343) / 2.0;

        sendDataOverBTwithFLOATConversion(distance_cm);

        sleep_ms(100); // Small delay before next measurement
        */
    }

}