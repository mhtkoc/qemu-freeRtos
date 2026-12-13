#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
#include "mps2-an386.h" // Kendi UART sürücü başlığın
#include "semaphore_test.h"

SemaphoreHandle_t xBinarySemaphore;

/* Sinyal Gönderen Görev (Öncelik 1) */
void vSignalSenderTask(void *pvParameters)
{
    for (;;)
    {
        vTaskDelay(pdMS_TO_TICKS(1500)); // 1.5 saniyede bir olay üret
        uart_puts("[Sender] Sinyal gonderiliyor...\n");
        xSemaphoreGive(xBinarySemaphore);
    }
}

/* Sinyali Bekleyen Görev (Öncelik 2) */
void vSignalReceiverTask(void *pvParameters)
{
    for (;;)
    {
        /* Sinyal gelene kadar sonsuza dek bekle (Blocked) */
        if (xSemaphoreTake(xBinarySemaphore, portMAX_DELAY) == pdTRUE)
        {
            uart_puts("  [Receiver] Sinyal alindi! Islem yapiliyor...\n\n");
        }
    }
}

void semaphore_test(void)
{
    uart_puts("\n>>> QEMU FreeRTOS Binary Semaphore Testi <<< \n\n");
    /* Binary Semaphore oluştur */
    xBinarySemaphore = xSemaphoreCreateBinary();

    if (xBinarySemaphore != NULL)
    {
        xTaskCreate(vSignalSenderTask, "SigSender", 256, NULL, 1, NULL);
        xTaskCreate(vSignalReceiverTask, "SigReceiver", 256, NULL, 2, NULL);

        vTaskStartScheduler(); // Scheduler'ı başlat
    }
    else
    {
        uart_puts("Semaphore olusturulamadi!\n");
    }
}