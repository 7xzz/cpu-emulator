#include "cpu.h"
#include "mem.h"
#include "clock.h"

CPU make_cpu()
{
  CPU cpu;

  CLOCK clock = make_clock();
  cpu.clock = clock;

  // flags
  cpu.FLAGS = 0b00000000;

  // setup cpu methods
  cpu.reset = CPU_reset;
  cpu.run = CPU_run;
  cpu.execute = CPU_execute;
  cpu.fetch = CPU_fetch;

  // reset cpu values;
  cpu.reset(&cpu);

  return cpu;
}

void CPU_reset(CPU* cpu)
{
  cpu->PC = 0x00;
  cpu->SP = 0xFF;

  cpu->A = 0x00;
  cpu->X = 0x00;
}

void CPU_run(int cycles, CPU* cpu, MEM* memory)
{
  if (cycles >= 0)
  {
    cpu->clock.cycles = cycles;
  }
  else
  {
    cpu->clock.infinite = 1;
  }

  cpu->STATUS = CPU_RUNNING;

  while(cpu->STATUS == CPU_RUNNING)
  {
    Byte ins = cpu->fetch(cpu, memory);
    
    if (cpu->STATUS == CPU_OUT_OF_CYCLES)
    {
      return;
    }
    else if (cpu->STATUS == CPU_HALTED)
    {
      return;
    }
    else if (cpu->STATUS == CPU_BREAK)
    {
      return;
    }

    cpu->execute(ins, cpu, memory);
  
    if (cpu->STATUS == CPU_OUT_OF_CYCLES)
    {
      return;
    }
    else if (cpu->STATUS == CPU_HALTED)
    {
      return;
    }
    else if (cpu->STATUS == CPU_BREAK)
    {
      return;
    }
  }
}

void CPU_execute(Byte ins, CPU* cpu, MEM* memory)
{
  switch(ins)
  {
    // LOAD
    case LDA_IM:
    {
      Byte data = cpu->fetch(cpu, memory);
      cpu->A = data;
    } break;

    case LDA_ZP:
    {
      Byte address = cpu->fetch(cpu, memory);
      Byte data = memory->read(cpu, memory, address);
      cpu->A = data;
    } break;

    case LDX_IM:
    {
      Byte data = cpu->fetch(cpu, memory);
      cpu->X = data;
    } break;

    case LDX_ZP:
    {
      Byte address = cpu->fetch(cpu, memory);
      Byte data = memory->read(cpu, memory, address);
      cpu->X = data;
    } break;

    case LDY_IM:
    {
      Byte data = cpu->fetch(cpu, memory);
      cpu->Y = data;
    } break;

    case LDY_ZP:
    {
      Byte address = cpu->fetch(cpu, memory);
      Byte data = memory->read(cpu, memory, address);
      cpu->Y = data;
    } break;
    
    // STORE
    case STA_IM:
    {
      Byte address = cpu->fetch(cpu, memory);
      Byte data = cpu->A;
      memory->write(cpu, memory, address, data);
    } break;

    case STA_ZP:
    {
      Byte data = cpu->A;
      Byte address = cpu->fetch(cpu, memory);
      memory->write(cpu, memory, address, data);
    } break;

    case STX_IM:
    {
      Byte address = cpu->fetch(cpu, memory);
      Byte data = cpu->X;
      memory->write(cpu, memory, address, data);
    } break;

    case STX_ZP:
    {
      Byte data = cpu->X;
      Byte address = cpu->fetch(cpu, memory);
      memory->write(cpu, memory, address, data);
    } break;
    
    case STY_IM:
    {
      Byte address = cpu->fetch(cpu, memory);
      Byte data = cpu->Y;
      memory->write(cpu, memory, address, data);
    } break;

    case STY_ZP:
    {
      Byte data = cpu->Y;
      Byte address = cpu->fetch(cpu, memory);
      memory->write(cpu, memory, address, data);
    } break;
    
    // TRANSFER
    case TAX:
    {
      Byte data = cpu->A;
      cpu->X = data;
    } break;

    case TXA:
    {
      Byte data = cpu->X;
      cpu->A = data;
    } break;

    case TAY:
    {
      Byte data = cpu->A;
      cpu->Y = data;
    } break;

    case TYA:
    {
      Byte data = cpu->Y;
      cpu->A = data;
    } break;
    
    // ARITHMETIC
    case ADC_IM:
    {
      Byte data = cpu->fetch(cpu, memory);
      Byte carry = (cpu->FLAGS & FLAG_C);
      int result = cpu->A + data + carry;

      if (result > 0xFF)
      {
        cpu->FLAGS |= FLAG_C;
      }
      else
      {
        cpu->FLAGS &= ~FLAG_C;
      }

      cpu->A = (Byte)(result & 0xFF);
    } break;

    case ADC_ZP:
    {
      Byte address = cpu->fetch(cpu, memory);
      Byte data = memory->read(cpu, memory, address);
      Byte carry = (cpu->FLAGS & FLAG_C);
      int result = cpu->A + data + carry;

      if (result > 0xFF)
      {
        cpu->FLAGS |= FLAG_C;
      }
      else
      {
        cpu->FLAGS &= ~FLAG_C;
      }
    } break;
    
    case SBC_IM:
    {
      Byte data = cpu->fetch(cpu, memory);
      Byte carry = (cpu->FLAGS & FLAG_C);
      int result = cpu->A - data - (1 - carry);

      if (result >= 0)
      {
        cpu->FLAGS |= FLAG_C;
      }
      else
      {
        cpu->FLAGS &= ~FLAG_C;
      }
    } break;

    case SBC_ZP:
    { 
      Byte address = cpu->fetch(cpu, memory);
      Byte data = memory->read(cpu, memory, address);
      Byte carry = (cpu->FLAGS & FLAG_C);
      int result = cpu->A - data - (1 - carry);

      if (result >= 0)
      {
        cpu->FLAGS |= FLAG_C;
      }
      else
      {
        cpu->FLAGS &= ~FLAG_C;
      }
    } break;

    case INA:
    {
      cpu->A++;
    } break;

    case INX:
    {
      cpu->X++;
    } break;

    case INY:
    {
      cpu->Y++;
    } break;
    
    // CONTROL
    case SKP:
    {
      return;
    }

    case HLT:
    {
      cpu->STATUS = CPU_HALTED;
    }
    default:
    {
      printf("Error: Unkown opcode\n");
      cpu->STATUS = CPU_HALTED;
    }
  }
  return;
}

Byte CPU_fetch(CPU* cpu, MEM* memory)
{
  Byte ins = memory->read(cpu, memory, cpu->PC);
  cpu->PC++;

  return ins;
}
