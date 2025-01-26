#include "../include/common.h"

void sendDataOverUART(const char datatosend)
{
        if (uart_is_writable(UART1_ID))
        {
            uart_putc(UART1_ID,datatosend);
            sleep_ms(50);
        }

}

void sendDataOverDebug(const int datatosend)
{
        if (uart_is_writable(UART2_ID))
        {
            uart_putc(UART2_ID,datatosend);
            sleep_ms(50);
        }
    uart_putc(UART2_ID,'\n');
}