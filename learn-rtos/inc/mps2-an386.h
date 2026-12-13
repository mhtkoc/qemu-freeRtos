#ifndef MPS2_AN386_H
#define MPS2_AN386_H

#include <stdint.h>

#define UART0_BASE (0x40004000)
#define UART0_DATA (*((volatile uint32_t *)(UART0_BASE + 0x00)))
#define UART0_STATE (*((volatile uint32_t *)(UART0_BASE + 0x04)))
#define UART0_CTRL (*((volatile uint32_t *)(UART0_BASE + 0x08)))

void uart0_init(void);
void uart_putc(char c);
void uart_puts(const char *str);
void uart_send_num(int num);

#endif /* MPS2_AN386_H */
