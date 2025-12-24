#ifndef __HILL_CIPHER_HPP
#define __HILL_CIPHER_HPP

#include "matrix.hpp"

// ax + by = gcd(a, b)
int extended_euclidean(int a, int b, int &x, int &y);

int mod_inverse(int a, int mod);

void get_random_K(Matrix2x2 &P, Matrix2x2 &D, Matrix2x2 &P_inverse, Matrix2x2 &K, int &attempt);

void diagonalize_K(Matrix2x2 K, Matrix2x2 &P, Matrix2x2 &D, Matrix2x2 &P_inverse);

#endif