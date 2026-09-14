#include "FreeRTOS.h"
#include "task.h"
#define UART0_BASE (0x40004000)
#define UART0_DATA (*((volatile uint32_t *)(UART0_BASE + 0x00)))
#define UART0_STATE (*((volatile uint32_t *)(UART0_BASE + 0x04)))
#define UART0_CTRL (*((volatile uint32_t *)(UART0_BASE + 0x08)))

void uart_init(void) {
  /* TX aktif (bit 0 = TX enable) */
  UART0_CTRL = 1;
}

void uart_putc(char c) {
  /* TX Buffer boşalana kadar bekle (bit 0 = TX buffer full) */
  while ((UART0_STATE & 1) != 0)
    ;
  UART0_DATA = (uint32_t)c;
}

void uart_puts(const char *str) {
  while (*str) {
    uart_putc(*str++);
  }
}

void vTestTask(void *pvParameters) {
  (void)pvParameters;
  for (;;) {
    uart_puts("FreeRTOS QEMU uzerinde calisiyor!\n");
    vTaskDelay(pdMS_TO_TICKS(1000)); /* 1 saniye bekle */
  }
}

// int main(void) {
//   uart_init();
//   uart_puts("\n\n>>> QEMU UART TEST: BASARILI <<<\n\n");

//   /* FreeRTOS'u başlatmadan önce burada kilitlenelim */
//   while (1)
//     ;
// }

int main(void) {
  uart_init();
  uart_puts("\n>>> QEMU Baslatildi, FreeRTOS Baslatiliyor... <<<\n");

  xTaskCreate(vTestTask, "TestTask", 256, NULL, 1, NULL);
  vTaskStartScheduler();

  /* Çizelgeleyici başarılı başlarsa buraya asla gelinmez */
  while (1)
    ;
}

// int main(void) {
//   uart_puts("\n--- QEMU Baslatildi ---\n"); /* Test satırı */

//   xTaskCreate(vTestTask, "TestTask", 256, NULL, 1, NULL);
//   vTaskStartScheduler();

//   while (1)
//     ; /* Çizelgeleyici başlarsa buraya düşmez */
// }