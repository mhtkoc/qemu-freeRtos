#ifndef FREERTOS_CONFIG_H
#define FREERTOS_CONFIG_H

#include <stdint.h>

#define configUSE_PREEMPTION 1
#define configUSE_IDLE_HOOK 0
#define configUSE_TICK_HOOK 0
#define configCPU_CLOCK_HZ (25000000UL) /* MPS2 varsayılan saat frekansı */
#define configTICK_RATE_HZ ((TickType_t)1000) /* 1 ms tick periyodu */
#define configMAX_PRIORITIES (5)
#define configMINIMAL_STACK_SIZE ((uint16_t)128)
#define configTOTAL_HEAP_SIZE ((size_t)(32 * 1024)) /* 32 KB Heap */
#define configMAX_TASK_NAME_LEN (16)
#define configUSE_16_BIT_TICKS 0
#define configIDLE_SHOULD_YIELD 1
#define INCLUDE_vTaskDelay 1

/* Cortex-M Kesme Öncelik Tanımları */
#define configKERNEL_INTERRUPT_PRIORITY (255)
#define configMAX_SYSCALL_INTERRUPT_PRIORITY (191) /* 0xBF */

#endif /* FREERTOS_CONFIG_H */