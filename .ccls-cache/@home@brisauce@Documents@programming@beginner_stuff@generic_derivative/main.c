/*  
 *  Based on the real and complex numerical derivative calculating programs you created, 
 *  can you make them function based on a function pointer and some generic value?
 *
 *  Can you use the generic real derivatives to implement newton's method for finding roots?
 *
 *  Can you find the real zeroes of polynomials?
 *
 *  Can you find the complex zeroes of polynomials?
 */



#include <stdio.h>
#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <complex.h>

#include "arena.h"
#include "CLI.h"
#include "complex_deriv.h"

double polynom (double x)
{
  return 3 * pow(x, 3.0) + (2 * pow(x, 2.0)) + x + 13;
}

double genNumericalDerivative (double (* F)(double), double x)
{
  //  Best way I can think of to implement a limit at the moment
  return (F(x) - F(x - .001))/(x - (x - .001));
}

double findLineXint (double m, double b)
{
  //  y = mx + b 
  //  0 = mx + b 
  //  -mx = b 
  //  x = -(b/m)
  return -1.0 * (b / m);
}

double findLineYint (double x, double y, double slope)
{
  //  y = m(x) + b
  //  y - b = m(x)
  //  -b = m(x) - y
  //  b = (-1 * m * x) + y
  return (-1.0 * slope * x) + y;
}

double newtonMethod (double (* f) (double), 
                     double (* F) (double (*) (double), double), 
                     double guess,
                     uint16_t iterations)
{
  //  From some generic function f(x), find F(x) such that F(x) is the first numerical derivative 
  //  of f(x) at an input x. X is the guess. 
  //
  //  Find the point where the line described by the point (x,f(x)) with slope F(x) crosses 
  //  the x axis (where y is 0).
  //
  //  Use this point as the new guess, and repeat until f(x) = 0, or is close enough to 0 to 
  //  be reasonably assumed to be the root.
  

  
  double x_intercept;
  for (uint16_t i = 0; i < iterations; i++)
  {
    
    double y = f(guess);
    double m = F(f, guess);
    double b = findLineYint(guess, y, m);
    x_intercept = findLineXint(m, b);

    if (f(x_intercept) == 0.0)
    {
      return x_intercept;
    }
    
    guess = x_intercept;
  }

  return x_intercept;
}

void real_program (arena * program_arena)
{
  double guess = 7.0;
  double result = newtonMethod(polynom, genNumericalDerivative, guess, program_arena->iterations);

  printf(
    "Starting from %.1lf, and with %d iterations of newton's method, the closest to a root we could get was:\n",
         guess, program_arena->iterations);
  printf("x = %.3lf\nf(x) = %.3lf\n", result, polynom(result));


}

void complex_program (arena * program_arena)
{
  complex double guess = 7.0 + (4 * I);
  complex double result_x = cnewtonMethod(cpolynom, cgenNumericalDerivative, guess, program_arena->iterations);
  complex double result_y = cpolynom(result_x);

  printf(
"Starting from %.1lf + (%.1lfi), and with %d iterations of newton's method, the closest \
to a root we could get was:\n",
         creal(guess), cimag(guess), program_arena->iterations);
  printf("x = %.3lf + (%.3lfi)\nf(x) = %.3lf + (%.3lfi)\n", 
         creal(result_x), cimag(result_x),
         creal(result_y), cimag(result_y));
  


}

int main (int argc, char ** argv)
{
  arena * program_arena = parseCLI(argc, argv);

  if (program_arena->is_complex)
  {
    complex_program(program_arena);
  }
  else
  {
    real_program(program_arena);
  }

  free(program_arena);

}





