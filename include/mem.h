#ifndef MEM_H
#define MEM_H

#include "cpu.h"

typedef struct MEM MEM;

// Function declarations
Byte MEM_write(CPU* cpu, MEM* memory, Byte address, Byte data);
Byte MEM_read(CPU* cpu, MEM* memory, Byte address);

struct MEM
{
  // Data
  Byte *blocks;
  int size;

  // Methods
  Byte (*write)(CPU* cpu, MEM* memory, Byte address, Byte data);
  Byte (*read)(CPU* cpu, MEM* memory, Byte address);
};

MEM make_memory(int size);

#endif
