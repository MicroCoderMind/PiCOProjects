#include "../include/common.h"

#if defined (__DEBUGBT__)
/** UART Interrupt Handler */
void uartInterruptHandler(void)
{
    char temp[1];
    while (uart_is_readable(UART1_ID))
    {
        temp[0] = uart_getc(UART1_ID);
        if (uart_is_writable(UART2_ID))
        {
            if (temp[0] != 0x0d)
            {
                uart_putc(UART2_ID, temp[0]);
            }
            else
            {
                uart_putc(UART2_ID, '\r');
                uart_putc(UART2_ID, '\n');
            }
        }
    }
}

/** UART Bluetooth Interrupt Handler */
void uartBTInterruptHandler(void)
{
    char temp[1];
    gpio_put(LED_PIN,OFF);
    while (uart_is_readable(UART2_ID))
    {
        temp[0] = uart_getc(UART2_ID);
        if (uart_is_writable(UART1_ID))
        {
            uart_putc(UART1_ID, temp[0]);
        }
    }
}

#elif defined (__FUNCTION__)
/** UART Interrupt Handler */
void uartInterruptHandler(void)
{
    char temp[1];
    while (uart_is_readable(UART1_ID))
    {
        temp[0] = uart_getc(UART1_ID);
        if (temp[0] != '\0')
        {
            MOTOR_DES_FUNC = temp[0];
            DATAINBUFFER = ON;
            temp[0] = '\0';
        }
    }
}
/** UART Bluetooth Interrupt Handler */
void uartBTInterruptHandler(void)
{
    char temp[1];
    while (uart_is_readable(UART2_ID))
    {
        temp[0] = uart_getc(UART2_ID);
        if (temp[0] != '\0')
        {
            MOTOR_DES_FUNC = temp[0];
            DATAINBUFFER = ON;
            temp[0] = '\0';
        }
    }
}

#endif
