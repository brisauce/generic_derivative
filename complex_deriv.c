#include <math.h>
#include <complex.h>
#include <stdint.h>


complex double cpolynom (complex double x)
{
  
  return 3 * cpow(x, 3.0) + (2 * cpow(x, 2.0)) + x + 13;
}

complex double cgenNumericalDerivative (complex double (* F)(complex double), complex double x)
{
  //  Best way I can think of to implement a limit at the moment
  return (F(x) - F(x - .001))/(x - (x - .001));
}

complex double cfindLineXint (complex double m, complex double b)
{
  //  y = mx + b 
  //  0 = mx + b 
  //  -mx = b 
  //  x = -(b/m)
  return -1.0 * (b / m);
}

complex double cfindLineYint (complex double x, complex double y, complex double slope)
{
  //  y = m(x) + b
  //  y - b = m(x)
  //  -b = m(x) - y
  //  b = (-1 * m * x) + y
  return (-1.0 * slope * x) + y;
}

complex double cnewtonMethod (complex double (* f) (complex double), 
                     complex double (* F) (complex double (*) (complex double), complex double), 
                     complex double guess,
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
  

  
  complex double x_intercept;
  for (uint16_t i = 0; i < iterations; i++)
  {
    
    complex double y = f(guess);
    complex double m = F(f, guess);
    complex double b = cfindLineYint(guess, y, m);
    x_intercept = cfindLineXint(m, b);

    if (f(x_intercept) == 0.0)
    {
      return x_intercept;
    }
    
    guess = x_intercept;
  }

  return x_intercept;
}
