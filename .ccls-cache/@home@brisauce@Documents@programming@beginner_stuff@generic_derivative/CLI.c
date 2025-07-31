#include <stdio.h>
#include <stdlib.h>
#include <string.h>


#include "arena.h"
#include "build/generic_derivativeConfig.h"


void helpAndExit (int exit_status)
{
  printf("Generic derivative version %d.%d.%d\n\
  Pass options to the program like this:\n\
./generic_derivative (iterations) [--complex] [--help]\n\n", 
         generic_derivative_VERSION_MAJOR, 
         generic_derivative_VERSION_MINOR,
         generic_derivative_VERSION_PATCH);
  puts("Options:\n\
  --help              display this menu\n\
  --complex           run the version of this program which deals with complex numbers\n\
  (iterations)        Iterations of newton's method of finding roots of functions which will be\n\
                      run. Pass as a base 10 number. If no number is passed, the program will error.");
  exit(exit_status);
}

arena * parseCLI (int argc, char ** argv)
{
  arena * program_arena = calloc(1, sizeof(arena));

  if (argc > 3)
  {
    puts("Too many arguments passed. For help, pass --help.");
    free(program_arena);
    exit(EXIT_FAILURE);
  }

  if (argc < 2)
  {
    puts("You must pass the number of iterations of newton's method to run at minimum.\n\
For help, pass --help.");
    free(program_arena);
    exit(EXIT_FAILURE);
  }

  for (int i = 1; i < argc; i++)
  {
    if (strtoul(argv[i], NULL, 10))
    {
      if (!program_arena->iterations)
      {
        program_arena->iterations = strtoul(argv[i], NULL, 10);
      }
      else
      {
        puts("Passed more than one argument for the iterations option.");
        free(program_arena);
        helpAndExit(EXIT_FAILURE);
      }
    }
    if (!strcmp(argv[i], "-help") || !strcmp(argv[i], "--help") || !strcmp(argv[i], "-h"))
    {
      free(program_arena);
      helpAndExit(EXIT_SUCCESS);
    }
    if (!strcmp(argv[i], "--complex") || !strcmp(argv[i], "-complex"))
    {
      program_arena->is_complex = true;
    }
  }

  if (!program_arena->iterations)
  {
    puts("You must pass the number of iterations to run newton's method at minimum.\n\
For help, pass --help as an argument.");
    free(program_arena);
    exit(EXIT_FAILURE);
  }
  
  return program_arena;
}
