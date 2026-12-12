#include "mps2-an386.h"



void uart_init(void) { UART0_CTRL = 1; /* TX enable */ }

void uart_putc(char c) {
  while ((UART0_STATE & 1) != 0)
    ;
  UART0_DATA = (uint32_t)c;
}

void uart_puts(const char *str) {
  while (*str) {
    uart_putc(*str++);
  }
}

/* Sayıyı metne çevirip UART'a basmak için basit bir yardımcı fonksiyon */
void uart_send_num(int num) {
    char buf[10];
    int i = 0;
    if (num == 0) { uart_putc('0'); return; }
    while (num > 0) {
        buf[i++] = (num % 10) + '0';
        num /= 10;
    }
    while (--i >= 0) uart_putc(buf[i]);
}