#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "asmb.h"
#include "cpu.h"
#include "cpu_ins.h"
#include "mem.h"

INSTRUCTIONS asmb_table[] = {
    // Control
    { "NIL",    0x00, 0 },
    { "HLT",    0xFF, 0 },
    { "SKP",    0xEE, 0 },

    // IO - Load Accumulator
    { "LDA_IM", 0xA1, 1 },
    { "LDA_ZP", 0xA2, 1 },

    // IO - Load X Register
    { "LDX_IM", 0xB1, 1 },
    { "LDX_ZP", 0xB2, 1 },

    // IO - Load Y Register
    { "LDY_IM", 0xC1, 1 },
    { "LDY_ZP", 0xC2, 1 },

    // IO - Store Accumulator
    { "STA_IM", 0xA3, 1 },
    { "STA_ZP", 0xA4, 1 },

    // IO - Store X Register
    { "STX_IM", 0xB3, 1 },
    { "STX_ZP", 0xB4, 1 },

    // IO - Store Y Register
    { "STY_IM", 0xC3, 1 },
    { "STY_ZP", 0xC4, 1 },

    // IO - Register Transfers
    { "TAX",    0xAB, 0 },
    { "TXA",    0xBA, 0 },
    { "TAY",    0xAC, 0 },
    { "TYA",    0xCA, 0 },

    // Arithmetic
    { "ADC_IM", 0xA5, 1 },
    { "ADC_ZP", 0xA7, 1 },
    { "SBC_IM", 0xA6, 1 },
    { "SBC_ZP", 0xA8, 1 },

    // Increments
    { "INA",    0xA9, 0 },
    { "INX",    0xB9, 0 },
    { "INY",    0xC9, 0 }
};

int ins_size = sizeof(asmb_table) / sizeof(INSTRUCTIONS);

ASMB make_asmb(MEM* memory)
{
  ASMB asmb;
  asmb.memory = memory;
  asmb.assemble = ASMB_assemble;

  return asmb;
}

void ASMB_assemble(ASMB* asmb, const char* file_path)
{
  FILE* file = fopen(file_path, "r");

  if (file == NULL)
  {
    printf("Error: file not found.");
    return;
  }
  
  int mem_index = 0x00;
  char command[32];

  while (fscanf(file, "%31s", command) != EOF)
  {
    for (int i = 0; i < ins_size; i++)
    {
      if (strcmp(command, asmb_table[i].name) == 0 )
      {
        asmb->memory->blocks[mem_index++] = asmb_table[i].opcode;
        if (asmb_table[i].arg)
        {
          unsigned int data;
          fscanf(file, "%X", &data);
          asmb->memory->blocks[mem_index++] = (Byte)data;
        }

        break;
      }
    }
  }
}
