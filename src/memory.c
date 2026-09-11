#include "cpu.h"
#include "memory.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

MEMORY make_memory(void)
{
  printf("Making the MEMORY\n");
  MEMORY memory;

  memset(memory.blocks, 0, sizeof(memory.blocks));

  return memory;
}

Byte memory_read(Word address, CPU* cpu, const MEMORY* memory)
{
  cpu_step(cpu);
  Byte data = memory->blocks[address];
  return data;
}

void memory_write(Word address, Byte data, CPU* cpu, MEMORY* memory)
{
  cpu_step(cpu);
  memory->blocks[address] = data;
}
