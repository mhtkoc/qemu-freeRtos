#include "FreeRTOS.h"
#include "mps2-an386.h"
#include "multitasking_test.h"
#include "queue_test.h"

int main(void)
{

  /* Testi başlat */
  // multitasking_test();
  queue_test();

  while (1)
    ;
}