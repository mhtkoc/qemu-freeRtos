#include "FreeRTOS.h"
#include "task.h"

#define UART0_BASE (0x40004000)
#define UART0_DATA (*((volatile uint32_t *)(UART0_BASE + 0x00)))
#define UART0_STATE (*((volatile uint32_t *)(UART0_BASE + 0x04)))
#define UART0_CTRL (*((volatile uint32_t *)(UART0_BASE + 0x08)))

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

/* Yüksek Öncelikli Görev (Priority 2) */
void vHighPriorityTask(void *pvParameters) {
  for (;;) {
    uart_puts("[YUKSEK ONCELIK] Yuksek oncelikli gorev calisiyor...\n");
    /* 1000 ms (1 saniye) boyunca gorevi blokla (Blocked state).
       Bu surede CPU alt oncelikli goreve devredilir. */
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}

/* Düşük Öncelikli Görev (Priority 1) */
void vLowPriorityTask(void *pvParameters) {
  for (;;) {
    uart_puts("  [DUSUK ONCELIK] Dusuk oncelikli gorev calisiyor.\n");
    vTaskDelay(pdMS_TO_TICKS(500));
  }
}

int main(void) {
  uart_init();
  uart_puts("\n>>> QEMU FreeRTOS Coklu Gorev Testi <<< \n\n");

  /* Gorevlerin Oluşturulması */
  xTaskCreate(vHighPriorityTask, "HighTask", 256, NULL, 2, NULL);
  xTaskCreate(vLowPriorityTask, "LowTask", 256, NULL, 1, NULL);

  /* Çizelgeleyiciyi Başlat */
  vTaskStartScheduler();

  while (1)
    ;
}