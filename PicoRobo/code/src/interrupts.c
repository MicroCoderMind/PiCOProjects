#include "../include/common.h"

void uartInterruptHandler(void) {
    int chars_rxed = 0;
    char temp;
    while (uart_is_readable(UART1_ID)) {};
}

void uartDebugInterruptHandler(void) {
    int chars_rxed = 0;
    while (uart_is_readable(UART2_ID)) {}
}