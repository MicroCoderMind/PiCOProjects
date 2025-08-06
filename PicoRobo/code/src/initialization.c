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
    pwm_set_wrap(MOTOR_L_SLICE,10);
    pwm_set_wrap(MOTOR_R_SLICE,10);
    pwm_set_enabled(MOTOR_L_SLICE,1);
    pwm_set_enabled(MOTOR_R_SLICE,1);
}

void initUartBT(void)
{
    uart_init(UART2_ID, 2400);
    gpio_set_function(UART2_TX_PIN, UART_FUNCSEL_NUM(UART2_ID, UART2_TX_PIN));
    gpio_set_function(UART2_RX_PIN, UART_FUNCSEL_NUM(UART2_ID, UART2_RX_PIN));
#if defined (__DEBUG__ )
    uart_set_baudrate(UART2_ID, BAUD_RATE_BT_DEBUG);
#elif defined (__FUNCTION__)
    uart_set_baudrate(UART2_ID, BAUD_RATE);
#endif
    uart_set_hw_flow(UART2_ID, false, false);
    uart_set_format(UART2_ID, DATA_BITS, STOP_BITS, PARITY);
    uart_set_fifo_enabled(UART2_ID, false);
    irq_set_exclusive_handler(UART1_IRQ, uartBTInterruptHandler);
    irq_set_enabled(UART1_IRQ, true);
    uart_set_irq_enables(UART2_ID, true, false);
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

void init(void)
{
    initMisc();
    initPWM();
    initUartBT();
    initUart();
    initSensors();
}

void initSensors(void)
{
    gpio_init(IR_SENSOR_LFC);
    gpio_init(IR_SENSOR_LBC);
    gpio_init(USS_SENSOR_TRIG_LC);
    gpio_init(USS_SENSOR_EDGE_LC);
    gpio_init(IR_SENSOR_RFC);
    gpio_init(IR_SENSOR_RBC);
    gpio_init(USS_SENSOR_TRIG_RC);
    gpio_init(USS_SENSOR_EDGE_RC);
    gpio_init(IR_SENSOR_FC);
    gpio_init(IR_SENSOR_BC);
    gpio_set_dir(IR_SENSOR_LFC, GPIO_IN);
    gpio_set_dir(IR_SENSOR_LBC, GPIO_IN);
    gpio_set_dir(USS_SENSOR_TRIG_LC, GPIO_OUT);
    gpio_put(USS_SENSOR_TRIG_LC, 0);
    gpio_set_dir(USS_SENSOR_EDGE_LC, GPIO_IN);
    gpio_set_dir(IR_SENSOR_RFC, GPIO_IN);
    gpio_set_dir(IR_SENSOR_RBC, GPIO_IN);
    gpio_set_dir(USS_SENSOR_TRIG_RC, GPIO_OUT);
    gpio_put(USS_SENSOR_TRIG_RC, 0);
    gpio_set_dir(USS_SENSOR_EDGE_RC, GPIO_IN);
    gpio_set_dir(IR_SENSOR_FC, GPIO_IN);
    gpio_set_dir(IR_SENSOR_BC, GPIO_IN);
}