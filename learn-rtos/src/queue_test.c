#include "FreeRTOS.h"
#include "queue.h"
#include "mps2-an386.h"
#include "queue_test.h"

/* Kuyruk Tutucumuz */
QueueHandle_t xTestQueue;

/* Gönderici Görev (Priority 1) */
void vSenderTask(void *pvParameters)
{
    int iValueToSend = 100;
    for (;;)
    {
        iValueToSend++;
        uart_puts("[Gonderici] Kuyruga veri gonderiliyor: ");
        uart_send_num(iValueToSend);
        uart_puts("\n");

        /* Veriyi kuyruğa gönder (xQueueSend) */
        xQueueSend(xTestQueue, &iValueToSend, 0);

        /* 2 saniye bekle */
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}

/* Alıcı Görev (Priority 2 - Daha Yüksek Öncelikli) */
void vReceiverTask(void *pvParameters)
{
    int iReceivedValue;
    for (;;)
    {
        /* Kuyruktan veri bekle (portMAX_DELAY: Veri gelene kadar sonsuza dek bloklan) */
        if (xQueueReceive(xTestQueue, &iReceivedValue, portMAX_DELAY) == pdPASS)
        {
            uart_puts("  [Alici] Kuyruktan veri alindi: ");
            uart_send_num(iReceivedValue);
            uart_puts("\n\n");
        }
    }
}

void queue_test(void)
{
    uart_init();
    uart_puts("\n>>> QEMU FreeRTOS Queue (Kuyruk) Testi <<< \n\n");

    /* 5 eleman kapasiteli 'int' kuyruğu oluşturuluyor */
    xTestQueue = xQueueCreate(5, sizeof(int));

    if (xTestQueue != NULL)
    {
        /* Görevler oluşturuluyor (Alıcı görevin önceliği daha yüksek!) */
        xTaskCreate(vSenderTask, "Sender", 256, NULL, 1, NULL);
        xTaskCreate(vReceiverTask, "Receiver", 256, NULL, 2, NULL);

        vTaskStartScheduler();
    }
}
