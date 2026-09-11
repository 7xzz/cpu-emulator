#ifndef MEMORY_H
#define MEMORY_H

#include <stdint.h>
#include "cpu.h"

#define MAX_MEMORY 0x10000

typedef struct MEMORY
{
  Byte blocks[MAX_MEMORY];
} MEMORY;

MEMORY make_memory(void);
Byte memory_read(Word address, CPU* cpu, const MEMORY* memory);
void memory_write(Word address, Byte data, CPU* cpu, MEMORY* memory);

#endif // MEMORY_H
