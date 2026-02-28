/*********************************File Header********************************
 * File Name          : globaldata.h
 * Description        : This file contains the global definitions and macros
 *                      used throughout the project.
 * Author             : Your Name
 * Date               : YYYY-MM-DD
 *****************************************************************************/
#ifndef __GLOBAL__
#define __GLOBAL__
#define OFF 0
#define ON 1
#define NO 0
#define YES 1
#define NA 5
#define TRUE 1
#define FALSE 0
#define AUTO 0
#define MANUAL 1
#define UART1_ID uart0
#define UART2_ID uart1
#define BAUD_RATE 115200
#define BAUD_RATE_BT_DEBUG 38400
#define DATA_BITS 8
#define STOP_BITS 1
#define PARITY UART_PARITY_NONE
#define LED_PIN 25

// We are using pins 0 and 1, but see the GPIO function select table in the
// datasheet for information on which other pins can be used.
#define UART1_TX_PIN 0
#define UART1_RX_PIN 1

#define UART2_TX_PIN 4
#define UART2_RX_PIN 5



#define MOTOR_L_F_EN 27
#define MOTOR_L_R_EN 26
#define MOTOR_R_F_EN 10
#define MOTOR_R_R_EN 8


#define MOTOR_L_F_FWD 15    //Left Front forward IN1
#define MOTOR_L_F_BWD 16    //Left Front Backward IN2
#define MOTOR_L_R_FWD 17    //Left Rear forward IN3
#define MOTOR_L_R_BWD 18    //Left Rear backward IN4
#define MOTOR_R_F_FWD 19    //Right Front forward IN1
#define MOTOR_R_F_BWD 20    //Right Front Backward IN2
#define MOTOR_R_R_FWD 21    //Right Rear forward IN3
#define MOTOR_R_R_BWD 22    //Right Rear backward IN4


#define USS_SENSOR_TRIG_LC 6
#define USS_SENSOR_EDGE_LC 7

#define USS_SENSOR_TRIG_RC 2
#define USS_SENSOR_EDGE_RC 3

#define IR_SENSOR_FRC 14
#define IR_SENSOR_FC 28
#define IR_SENSOR_FLC 12 //Actual


#define IR_SENSOR_RRC 13 //Actual
#define IR_SENSOR_RC 9 //Actual
#define IR_SENSOR_RLC 11 //Actual

#define MOTOR_L_F_SLICE pwm_gpio_to_slice_num(MOTOR_L_F_EN)
#define MOTOR_L_R_SLICE pwm_gpio_to_slice_num(MOTOR_L_R_EN)
#define MOTOR_R_F_SLICE pwm_gpio_to_slice_num(MOTOR_R_F_EN)
#define MOTOR_R_R_SLICE pwm_gpio_to_slice_num(MOTOR_R_R_EN)
#define LED_SLICE pwm_gpio_to_slice_num(LED_PIN)

#define MOTOR_L_F_CHANNEL pwm_gpio_to_channel(MOTOR_L_F_EN)
#define MOTOR_L_R_CHANNEL pwm_gpio_to_channel(MOTOR_L_R_EN)
#define MOTOR_R_F_CHANNEL pwm_gpio_to_channel(MOTOR_R_F_EN)
#define MOTOR_R_R_CHANNEL pwm_gpio_to_channel(MOTOR_R_R_EN)
#define LED_CHANNEL pwm_gpio_to_channel(LED_PIN)
#define PWM_MASK 32

#define NORMAL_CAPA 700
#define FULL_CAPA 1000
#define CAPA_JUMP 50
#define MOTOR_OFF 0

// PWM configuration
#define MOTOR_PWM_CLKDIV    125.0f    // 125MHz / 125 = 1MHz tick
#define MOTOR_PWM_WRAP      1000      // 1MHz / 1000 = 1kHz PWM freq


extern int MOTOR_RUNNING_CAPA;
extern volatile char MOTOR_DES_FUNC;
extern char MOTOR_CURR_FUNC;

extern volatile int DATAINBUFFER;
extern int LED_STATUS;
extern int OP_MODE;

extern int ObDetectedFront;
extern int ObDetectedRear;

#endif
/********************************End of File*******************************/
