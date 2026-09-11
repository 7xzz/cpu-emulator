#ifndef CPU_H
#define CPU_H

#include <stdint.h>

typedef uint8_t Byte; // 8-bit (0x00 -> 0xFF)
typedef uint16_t Word; // 16-bit (0x0000 -> 0xFFFF)

typedef struct MEMORY MEMORY;

typedef struct CPU
{
  Word PC;
  Word SP;
  
  Byte IR;

  Byte A, X, Y;

  Byte FLAGS;

  int steps;
  int max_steps;
} CPU;

CPU make_cpu();
void cpu_step(CPU* cpu);
Byte cpu_fetch(CPU* cpu, MEMORY* memory);
void cpu_execute(CPU* cpu, MEMORY* memory);

#endif // CPU_H
