#ifndef ASMB_H
#define ASMB_H

#include "mem.h"
#include "cpu.h"
typedef struct ASMB ASMB;
typedef struct INSTRUCTIONS INSTRUCTIONS;

void ASMB_assemble(ASMB* asmb, const char* file_path);

struct ASMB
{
  MEM* memory;
  void (*assemble)(ASMB* asmb, const char* file_path);
};

struct INSTRUCTIONS
{
  const char* name;
  Byte opcode;
  int arg;
};

ASMB make_asmb(MEM* memory);

#endif // !ASMB_H
