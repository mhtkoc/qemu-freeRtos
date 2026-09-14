#include <stdint.h>

/* Linker sembolleri */
extern uint32_t _estack;
extern uint32_t _etext;
extern uint32_t _sdata;
extern uint32_t _edata;
extern uint32_t _sbss;
extern uint32_t _ebss;
extern uint32_t _sidata;

/* Fonksiyon prototipleri */
int main(void);
void Reset_Handler(void);
void Default_Handler(void);

/* FreeRTOS Port Kesme Yöneticileri */
extern void vPortSVCHandler(void);
extern void xPortPendSVHandler(void);
extern void xPortSysTickHandler(void);

/* Cortex-M Vektör Tablosu */
__attribute__((section(".isr_vector"), used))
uint32_t * const g_pfnVectors[] = {
    (uint32_t *)&_estack,             /* Başlangıç Stack Pointer */
    (uint32_t *)Reset_Handler,        /* Reset */
    (uint32_t *)Default_Handler,      /* NMI */
    (uint32_t *)Default_Handler,      /* HardFault */
    (uint32_t *)Default_Handler,      /* MemManage */
    (uint32_t *)Default_Handler,      /* BusFault */
    (uint32_t *)Default_Handler,      /* UsageFault */
    0, 0, 0, 0,                       /* Ayrılmış */
    (uint32_t *)vPortSVCHandler,      /* SVCall (FreeRTOS) */
    (uint32_t *)Default_Handler,      /* Debug Monitor */
    0,                                /* Ayrılmış */
    (uint32_t *)xPortPendSVHandler,   /* PendSV (FreeRTOS Context Switch) */
    (uint32_t *)xPortSysTickHandler,  /* SysTick (FreeRTOS Tick Sayacı) */
};

void Reset_Handler(void) {
    /* Flash'tan RAM'e .data kopyalama */
    uint32_t *pSrc = &_sidata;
    uint32_t *pDst = &_sdata;
    while (pDst < &_edata) {
        *pDst++ = *pSrc++;
    }

    /* .bss bölümünü sıfırlama */
    pDst = &_sbss;
    while (pDst < &_ebss) {
        *pDst++ = 0U;
    }

    /* main'e geçiş */
    main();

    /* Sonsuz döngü */
    while (1);
}

void Default_Handler(void) {
    while (1);
}