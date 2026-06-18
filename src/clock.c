#include "cpu.h"
#include "clock.h"

CLOCK make_clock()
{
  CLOCK clock;
  
  clock.speed = 0;
  
  clock.reduce_cycle = CLOCK_reduce_cycle;

  return clock;
}

void CLOCK_reduce_cycle(CPU* cpu)
{
  cpu->clock.cycles--;

  clock_t current_t;

  while(1)
  {
    current_t = clock();
    if (current_t - last_t >= CLOCKS_PER_SEC / cpu->clock.speed)
    {
      break;
    }
  }

  last_t = current_t;

  if (cpu->clock.cycles <= 0 && cpu->clock.infinite == 0)
  {
    cpu->STATUS = CPU_OUT_OF_CYCLES;
    return;
  }
  else
  {
    return;
  }
}
