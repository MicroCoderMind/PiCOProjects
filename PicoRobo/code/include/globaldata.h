/***************************************************************************
*  File Name: global_data.h                                                *
*--------------------------------------------------------------------------*
*  Description: This file contains declarations of all global parameters   *
*               used in this project.                                      *
*                                                                          *
*--------------------------------------------------------------------------*
*  Comments:	                                                           *
*                                                                          *
***************************************************************************/
#ifndef __GLOBAL__
#define __GLOBAL__
#define OFF 0
#define ON 1
#define NO 0
#define YES 1
#define NA 5
#define TRUE 1
#define FALSE 0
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

#define MOTOR_L_SLICE pwm_gpio_to_slice_num(MOTOR_L_EN)
#define MOTOR_R_SLICE pwm_gpio_to_slice_num(MOTOR_R_EN)
#define LED_SLICE pwm_gpio_to_slice_num(LED_PIN)

#define MOTOR_L_CHANNEL pwm_gpio_to_channel(MOTOR_L_EN)
#define MOTOR_R_CHANNEL pwm_gpio_to_channel(MOTOR_R_EN)
#define LED_CHANNEL pwm_gpio_to_channel(LED_PIN)

#define MOTOR_L_EN 10
#define MOTOR_R_EN 14

#define MOTOR_L_FWD 21
#define MOTOR_L_BWD 20
#define MOTOR_R_FWD 19
#define MOTOR_R_BWD 18

#define PWM_MASK 32

#define NORMAL_CAPA 10
#define FULL_CAPA 10
#define CAPA_JUMP 0.5
#define MOTOR_OFF 0

extern uint MOTOR_RUNNING_CAPA;
extern volatile char MOTOR_DES_FUNC;
extern char MOTOR_CURR_FUNC;

extern volatile int DATAINBUFFER;
extern int LED_STATUS;

#endif
/********************************End of File*******************************/
