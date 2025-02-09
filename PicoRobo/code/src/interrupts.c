#include "../include/common.h"

void uartInterruptHandler(void) {
    int chars_rxed = 0;
    char temp;
    while (uart_is_readable(UART1_ID)) {};
}

<<<<<<< Updated upstream
void uartDebugInterruptHandler(void) {
    int chars_rxed = 0;
    while (uart_is_readable(UART2_ID)) {}
}
=======
void uartBTInterruptHandler(void)
{
    char temp;
    while (uart_is_readable(UART2_ID)) {
        temp = uart_getc(UART2_ID);
        if (uart_is_writable(UART1_ID))
        {
            uart_putc(UART1_ID,temp);
        }
    }
}

#elif defined (__FUNCTION__)
void uartInterruptHandler(void)
{
    char temp;
    while (uart_is_readable(UART1_ID)) {
        temp = uart_getc(UART1_ID);
        if (temp = '~')
        {
            MOTOR_CURR_FUNC = 'D';
            DATAINBUFFER = ON;
        }
    }
}

void uartBTInterruptHandler(void)
{
    char temp;
    while (uart_is_readable(UART2_ID)) {
        temp = uart_getc(UART2_ID);
        if (temp != '\0')
        {
            MOTOR_DES_FUNC = temp;
            DATAINBUFFER = ON;
            temp = '\0';
        }
        else{
            //sendDataOverUART(temp);
        }
    }
}
#endif
>>>>>>> Stashed changes
