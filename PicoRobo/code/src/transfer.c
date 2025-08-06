#include "../include/common.h"

/**
 * @brief Send data over UART
 * @param datatosend Data to send
 */
void sendDataOverUART(const char * datatosend)
{
    uint i;
    if (uart_is_writable(UART1_ID))
    {
        for (i=0;i<strlen(datatosend);)
        {
            uart_putc(UART1_ID,datatosend[i++]);
        }
    }
    uart_putc(UART1_ID,'\n');
    uart_putc(UART1_ID,'\r');
}

/**
 * @brief Send data over Bluetooth
 * @param datatosend Data to send
 */
void sendDataOverBT(const char * datatosend)
{
    uint i;
    if (uart_is_writable(UART2_ID))
    {
        for (i=0;i<strlen(datatosend);)
        {
            uart_putc(UART2_ID,datatosend[i++]);
        }
    }
    uart_putc(UART2_ID,'\n');
    uart_putc(UART2_ID,'\r');
}

void sendDataOverBTwithINTConversion(int datatosend)
{
    char buffer[10];
    sprintf(buffer, "%d", datatosend);
    sendDataOverBT(buffer);
}

void sendDataOverBTwithFLOATConversion(float datatosend)
{
    char buffer[10];
    sprintf(buffer, "%.0f", datatosend);
    sendDataOverBT(buffer);
}