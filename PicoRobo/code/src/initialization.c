#include "../include/common.h"

void initMisc(void)
{
    gpio_init(LED_PIN);
    gpio_init(MOTOR_L_FWD);
    gpio_init(MOTOR_L_BWD);
    gpio_init(MOTOR_R_FWD);
    gpio_init(MOTOR_R_BWD);
    gpio_init(MOTOR_L_EN);
    gpio_init(MOTOR_R_EN);
    gpio_set_dir(LED_PIN, GPIO_OUT);
    gpio_set_dir(MOTOR_L_FWD, GPIO_OUT);
    gpio_set_dir(MOTOR_L_BWD, GPIO_OUT);
    gpio_set_dir(MOTOR_R_FWD, GPIO_OUT);
    gpio_set_dir(MOTOR_R_BWD, GPIO_OUT);
    gpio_set_dir(MOTOR_L_EN, GPIO_OUT);
    gpio_set_dir(MOTOR_R_EN, GPIO_OUT);
}

void initPWM(void)
{
    gpio_set_function(MOTOR_L_EN, GPIO_FUNC_PWM);
    gpio_set_function(MOTOR_R_EN, GPIO_FUNC_PWM);
#if defined (__DEBUG__)
    gpio_set_function(LED_PIN, GPIO_FUNC_PWM);
    pwm_set_enabled(LED_SLICE,1);
    pwm_set_wrap(LED_SLICE,10);
#endif
    pwm_set_enabled(MOTOR_L_SLICE,1);
    pwm_set_enabled(MOTOR_R_SLICE,1);
    pwm_set_wrap(MOTOR_L_SLICE,10);
    pwm_set_wrap(MOTOR_R_SLICE,10);
}

void initUart(void)
{
    uart_init(UART1_ID, 2400);
    gpio_set_function(UART1_TX_PIN, UART_FUNCSEL_NUM(UART1_ID, UART1_TX_PIN));
    gpio_set_function(UART1_RX_PIN, UART_FUNCSEL_NUM(UART1_ID, UART1_RX_PIN));
    uart_set_baudrate(UART1_ID, BAUD_RATE);
    uart_set_hw_flow(UART1_ID, false, false);
    uart_set_format(UART1_ID, DATA_BITS, STOP_BITS, PARITY);
    uart_set_fifo_enabled(UART1_ID, false);
    irq_set_exclusive_handler(UART0_IRQ, uartInterruptHandler);
    irq_set_enabled(UART0_IRQ, true);
    uart_set_irq_enables(UART1_ID, true, false);
}

void initUartBT(void)
{
    uart_init(uart1, 2400);
    gpio_set_function(UART2_TX_PIN, UART_FUNCSEL_NUM(UART2_ID, UART2_TX_PIN));
    gpio_set_function(UART2_RX_PIN, UART_FUNCSEL_NUM(UART2_ID, UART2_RX_PIN));
    uart_set_baudrate(UART2_ID, BAUD_RATE);
    uart_set_hw_flow(UART2_ID, false, false);
    uart_set_format(UART2_ID, DATA_BITS, STOP_BITS, PARITY);
    uart_set_fifo_enabled(UART2_ID, false);
    irq_set_exclusive_handler(UART1_IRQ, uartBTInterruptHandler);
    irq_set_enabled(UART1_IRQ, true);
    uart_set_irq_enables(UART2_ID, true, false);
}