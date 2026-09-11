#include "cpu.h"
#include "memory.h"
#include <stdio.h>

CPU make_cpu()
{
  printf("Making the CPU\n");
  CPU cpu;

  cpu.PC = 0x0000;
  cpu.SP = 0xFFFF;
  cpu.A, cpu.X, cpu.Y = 0x00;
  cpu.IR = 0xEA;
  cpu.FLAGS = 0b00000000;

  return cpu;
}

void cpu_step(CPU* cpu)
{

  cpu->steps += 1;

  if (cpu->steps >= cpu->max_steps )
  {
    printf("-- CPU reached MAX STEPS --\n");
    return;
  }

}

Byte cpu_fetch(CPU* cpu, MEMORY* memory)
{
  cpu_step(cpu);
  Byte data = memory->blocks[cpu->PC];
  cpu->PC += 1;
  return data;
}

void cpu_execute(CPU* cpu, MEMORY* memory)
{
  // TOO COMPLEXE ( LEAVE FOR LATER )
}
