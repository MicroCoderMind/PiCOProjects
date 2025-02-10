#include "../include/common.h"

void sendDataOverUART(const char datatosend *)
{
    uint i;
    if (uart_is_writable(UART1_ID))
    {
        for (i=0;i<strlen(datatosend);)
        {
            uart_putc(UART1_ID,datatosend[i++]);
            sleep_ms(50);
        }
    }
}

void sendDataOverBT(const char datatosend *)
{
    uint i;
    if (uart_is_writable(UART2_ID))
    {
        for (i=0;i<strlen(datatosend);)
        {
            uart_putc(UART2_ID,datatosend[i++]);
            sleep_ms(50);
        }
    }
    uart_putc(UART2_ID,'\n');
}