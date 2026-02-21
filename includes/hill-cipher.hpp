#ifndef __HILL_CIPHER_HPP
#define __HILL_CIPHER_HPP

#include "matrix.hpp"
#include <iostream>

// ax + by = gcd(a, b)
int extended_euclidean(int a, int b, int &x, int &y);

int mod_inverse(int a, int mod);

void get_random_K(Matrix2x2 &P, Matrix2x2 &D, Matrix2x2 &P_inverse, Matrix2x2 &K, int &attempt);

void diagonalize_K(Matrix2x2 K, Matrix2x2 &P, Matrix2x2 &D, Matrix2x2 &P_inverse);

std::pair<char, char> hill_cipher_pair(std::pair<char, char> Tp, Matrix2x2 K, int k);

std::string hill_cipher_string(std::string Tp, Matrix2x2 K, int k);


#endif