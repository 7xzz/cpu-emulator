#include "cpu.h"
#include "mem.h"
#include "asmb.h"
#include <string.h>
#include <time.h>

clock_t last_t;

int main(int argc, char* argv[])
{
  if (argc < 2) 
  {
    printf("Usage: cpu_emu -c [FILE] -r\n");
    return 1;
  }

  CPU cpu = make_cpu();
  MEM memory = make_memory(0x100);
  ASMB asmb = make_asmb(&memory);
  
  char* file_path = NULL;
  int should_run = 0;
  int cycles = -1;
  int clock_speed = 5;

  for (int i = 1; i < argc; i++)
  {
    if (strcmp("-c", argv[i]) == 0)
    {
      if (i + 1 < argc)
      {
        file_path = argv[i + 1];
        i++;

        if (file_path == NULL)
        {
          printf("Error: no source file was provided to assemble.\n");
          return 1;
        }

        asmb.assemble(&asmb, file_path);
      }
      else
      {
        printf("Usage: cpu_emu -c [FILE]\n");
        free(memory.blocks);
        return 1;
      }
    }
    else if (strcmp("-r", argv[i]) == 0)
    {
      should_run = 1;

      if (i + 1 < argc)
      {
        cycles = atoi(argv[i + 1]);
        i++;
      }
    }
    else if (strcmp("-s", argv[i]) == 0)
    {
      if (i + 1 < argc)
      {
        clock_speed = atoi(argv[i + 1]);
        i++;
      }
    }
  }

  if (should_run)
  {
    last_t = clock();
    cpu.clock.speed = clock_speed;
    cpu.run(cycles, &cpu, &memory);
  }

  free(memory.blocks);
  return 0;
}
