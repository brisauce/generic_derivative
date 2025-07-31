#ifndef COMPLEX_DERIV_H
#define COMPLEX_DERIV_H

#include <complex.h>
#include <stdint.h> 


complex double cpolynom (complex double x);
complex double cgenNumericalDerivative (complex double (* F)(complex double), complex double x);
complex double cnewtonMethod (complex double (* f) (complex double), 
                     complex double (* F) (complex double (*) (complex double), complex double), 
                     complex double guess,
                     uint16_t iterations);

#endif
