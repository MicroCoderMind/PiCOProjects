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
#define DATA_BITS 8
#define STOP_BITS 1
#define PARITY    UART_PARITY_NONE
// We are using pins 0 and 1, but see the GPIO function select table in the
// datasheet for information on which other pins can be used.
#define UART1_TX_PIN 0
#define UART1_RX_PIN 1

#define UART2_TX_PIN 4
#define UART2_RX_PIN 5

#define MOTOR_L_SLICE 5
#define MOTOR_R_SLICE 6


#define LED_PIN 17
#define MOTOR_L_EN 10
#define MOTOR_R_EN 12

#define MOTOR_L_FWD 21
#define MOTOR_L_BWD 20
#define MOTOR_R_FWD 19
#define MOTOR_R_BWD 18

#define PWM_MASK 32

#define NORMAL_CAPA 7
#define FULL_CAPA 10
#define CAPA_JUMP 0.5
#define MOTOR_OFF 0

extern uint MOTOR_RUNNING_CAPA;
<<<<<<< Updated upstream
extern const uint LED_PIN;
=======
extern volatile char MOTOR_DES_FUNC;
extern char MOTOR_CURR_FUNC;

extern volatile int DATAINBUFFER;
extern int LED_STATUS;
>>>>>>> Stashed changes

#endif
/********************************End of File*******************************/
