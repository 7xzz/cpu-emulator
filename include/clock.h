#ifndef CLOCK_H
#define CLOCK_H

#include <time.h>

typedef struct CPU CPU;
typedef struct CLOCK CLOCK;

extern clock_t last_t;
void CLOCK_reduce_cycle(CPU* cpu);

struct CLOCK {
  double speed;
  int cycles;
  int infinite;

  void (*reduce_cycle)(CPU* cpu);
};

CLOCK make_clock();

#endif // CLOCK
