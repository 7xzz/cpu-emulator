#include "cpu.h"
#include "mem.h"
#include "clock.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

MEM make_memory(int size)
{
  MEM memory;

  memory.blocks = malloc(size * sizeof(Byte));
  memset(memory.blocks, 0xEE, size);
  memory.size = size;

  memory.write = MEM_write;
  memory.read = MEM_read;

  return memory;
}

Byte MEM_write(CPU* cpu, MEM* memory, Byte address, Byte data)
{
  printf("Writing 0x%.2X to 0x%.2X\n", data, address);
  memory->blocks[address] = data;
  cpu->clock.reduce_cycle(cpu);
  return NIL;
}

Byte MEM_read(CPU* cpu, MEM* memory, Byte address)
{
  printf("Reading data from 0x%.2X\n", address);
  Byte data = memory->blocks[address];
  cpu->clock.reduce_cycle(cpu);
  return data;
}
