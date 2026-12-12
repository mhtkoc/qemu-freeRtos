#include "multitasking_test.h"
#include "mps2-an386.h"

#include "FreeRTOS.h"
#include "task.h"

/* Yüksek Öncelikli Görev (Priority 2) */
void vHighPriorityTask(void *pvParameters)
{
    for (;;)
    {
        uart_puts("[YUKSEK ONCELIK] Yuksek oncelikli gorev calisiyor...\n");
        /* 1000 ms (1 saniye) boyunca gorevi blokla (Blocked state).
           Bu surede CPU alt oncelikli goreve devredilir. */
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

/* Düşük Öncelikli Görev (Priority 1) */
void vLowPriorityTask(void *pvParameters)
{
    for (;;)
    {
        uart_puts("  [DUSUK ONCELIK] Dusuk oncelikli gorev calisiyor.\n");
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

void multitasking_test(void)
{
    uart_init();
    uart_puts("\n>>> QEMU FreeRTOS Coklu Gorev Testi <<< \n\n");

    /* Görevlerin Oluşturulması */
    xTaskCreate(vHighPriorityTask, "HighTask", 256, NULL, 2, NULL);
    xTaskCreate(vLowPriorityTask, "LowTask", 256, NULL, 1, NULL);

    /* Çizelgeleyiciyi Başlat */
    vTaskStartScheduler();
}