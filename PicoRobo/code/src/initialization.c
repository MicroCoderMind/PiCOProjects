#include "../include/common.h"

void initMisc(void)
{
    gpio_init(LED_PIN);
    gpio_init(MOTOR_L_F_FWD);
    gpio_init(MOTOR_L_F_BWD);
    gpio_init(MOTOR_L_R_FWD);
    gpio_init(MOTOR_L_R_BWD);
    gpio_init(MOTOR_R_F_FWD);
    gpio_init(MOTOR_R_F_BWD);
    gpio_init(MOTOR_R_R_FWD);
    gpio_init(MOTOR_R_R_BWD);

    gpio_set_dir(LED_PIN, GPIO_OUT);
    gpio_set_dir(MOTOR_L_F_FWD, GPIO_OUT);
    gpio_set_dir(MOTOR_L_F_BWD, GPIO_OUT);
    gpio_set_dir(MOTOR_L_R_FWD, GPIO_OUT);
    gpio_set_dir(MOTOR_L_R_BWD, GPIO_OUT);
    gpio_set_dir(MOTOR_R_F_FWD, GPIO_OUT);
    gpio_set_dir(MOTOR_R_F_BWD, GPIO_OUT);
    gpio_set_dir(MOTOR_R_R_FWD, GPIO_OUT);
    gpio_set_dir(MOTOR_R_R_BWD, GPIO_OUT);

    // Safe startup state: all direction pins LOW
    gpio_put(MOTOR_L_F_FWD, OFF);
    gpio_put(MOTOR_L_F_BWD, OFF);
    gpio_put(MOTOR_L_R_FWD, OFF);
    gpio_put(MOTOR_L_R_BWD, OFF);
    gpio_put(MOTOR_R_F_FWD, OFF);
    gpio_put(MOTOR_R_F_BWD, OFF);
    gpio_put(MOTOR_R_R_FWD, OFF);
    gpio_put(MOTOR_R_R_BWD, OFF);
}

void initPWM(void)
{
    gpio_set_function(MOTOR_L_F_EN, GPIO_FUNC_PWM);
    gpio_set_function(MOTOR_L_R_EN, GPIO_FUNC_PWM);
    gpio_set_function(MOTOR_R_F_EN, GPIO_FUNC_PWM);
    gpio_set_function(MOTOR_R_R_EN, GPIO_FUNC_PWM);

    // Must set clkdiv BEFORE wrap and enable
    pwm_set_clkdiv(MOTOR_L_F_SLICE, MOTOR_PWM_CLKDIV);
    pwm_set_clkdiv(MOTOR_L_R_SLICE, MOTOR_PWM_CLKDIV);
    pwm_set_clkdiv(MOTOR_R_F_SLICE, MOTOR_PWM_CLKDIV);
    pwm_set_clkdiv(MOTOR_R_R_SLICE, MOTOR_PWM_CLKDIV);

    pwm_set_wrap(MOTOR_L_F_SLICE, MOTOR_PWM_WRAP);
    pwm_set_wrap(MOTOR_L_R_SLICE, MOTOR_PWM_WRAP);
    pwm_set_wrap(MOTOR_R_F_SLICE, MOTOR_PWM_WRAP);
    pwm_set_wrap(MOTOR_R_R_SLICE, MOTOR_PWM_WRAP);

    // Zero duty before enabling
    pwm_set_chan_level(MOTOR_L_F_SLICE, MOTOR_L_F_CHANNEL, 0);
    pwm_set_chan_level(MOTOR_L_R_SLICE, MOTOR_L_R_CHANNEL, 0);
    pwm_set_chan_level(MOTOR_R_F_SLICE, MOTOR_R_F_CHANNEL, 0);
    pwm_set_chan_level(MOTOR_R_R_SLICE, MOTOR_R_R_CHANNEL, 0);

    pwm_set_enabled(MOTOR_L_F_SLICE, true);
    pwm_set_enabled(MOTOR_L_R_SLICE, true);
    pwm_set_enabled(MOTOR_R_F_SLICE, true);
    pwm_set_enabled(MOTOR_R_R_SLICE, true);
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
    gpio_init(IR_SENSOR_FRC);
    gpio_init(IR_SENSOR_FC);
		gpio_init(IR_SENSOR_FLC);
    gpio_init(USS_SENSOR_TRIG_LC);
    gpio_init(USS_SENSOR_EDGE_LC);
    gpio_init(IR_SENSOR_RRC);
		gpio_init(IR_SENSOR_RLC);
    gpio_init(USS_SENSOR_TRIG_RC);
    gpio_init(USS_SENSOR_EDGE_RC);

    gpio_set_dir(IR_SENSOR_FRC, GPIO_IN);
    gpio_set_dir(IR_SENSOR_FC, GPIO_IN);
		gpio_set_dir(IR_SENSOR_FLC, GPIO_IN);
	  gpio_set_dir(IR_SENSOR_RRC, GPIO_IN);
	  gpio_set_dir(IR_SENSOR_RLC, GPIO_IN);
    gpio_set_dir(USS_SENSOR_TRIG_LC, GPIO_OUT);
    gpio_set_dir(USS_SENSOR_EDGE_LC, GPIO_IN);
    gpio_set_dir(USS_SENSOR_TRIG_RC, GPIO_OUT);
    gpio_set_dir(USS_SENSOR_EDGE_RC, GPIO_IN);
}