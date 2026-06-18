#ifndef CPU_H
#define CPU_H

#include <stdio.h>
#include <stdlib.h>

typedef unsigned char Byte;

typedef struct CPU CPU;
typedef struct MEM MEM;
typedef enum CPU_STATUS CPU_STATUS;

#include "clock.h"
#include "cpu_ins.h"

// CPU flags
#define FLAG_C 0b00000001 // carry
#define FLAG_Z 0b00000010 // zero
#define FLAG_N 0b10000000 // negative

// Function declarations
void CPU_reset(CPU* cpu);
void CPU_run(int cycles, CPU* cpu, MEM* memory);
void CPU_execute(Byte ins, CPU* cpu, MEM* memory);
Byte CPU_fetch(CPU* cpu, MEM* memory);

enum CPU_STATUS {
  CPU_RUNNING,
  CPU_OUT_OF_CYCLES,
  CPU_HALTED,
  CPU_BREAK,
};

struct CPU
{
  CPU_STATUS STATUS;
  // General
  Byte PC;
  Byte SP;
  CLOCK clock; // internal clock

  // Registers
  Byte A;
  Byte X;
  Byte Y;

  // Flags
  Byte FLAGS;

  // Methods
  void (*reset)(CPU* cpu);
  void (*run)(int cycles, CPU* cpu, MEM* memory);
  void (*execute)(Byte ins, CPU* cpu, MEM* memory);
  Byte (*fetch)(CPU* cpu, MEM* memory);
};

CPU make_cpu();

#endif
