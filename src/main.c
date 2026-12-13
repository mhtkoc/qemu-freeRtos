#include "FreeRTOS.h"
#include "mps2-an386.h"
#include "multitasking_test.h"
#include "queue_test.h"
#include "semaphore_test.h"

int main(void)
{

  uart0_init();
  /* Testi başlat */
  // multitasking_test();
  // queue_test();
  semaphore_test();

  while (1)
    ;
}