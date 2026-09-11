#include <stdio.h>
#include <stdlib.h>
#include "cpu.h"
#include "memory.h"

int main(void)
{
  printf("-- Initializing Emulator --\n");

  CPU cpu = make_cpu();
  MEMORY memory = make_memory();

  printf("-- Done Initializing --\n");



  printf("-- Ending Emulator --\n");
  return 0;
}
