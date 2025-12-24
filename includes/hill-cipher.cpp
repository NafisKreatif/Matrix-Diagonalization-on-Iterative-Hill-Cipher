#include "hill-cipher.hpp"
#include "matrix.hpp"
#include <random>
#include <iostream>

// ax + by = gcd(a, b)
int extended_euclidean(int a, int b, int &x, int &y)
{
    // Base Case
    if (a == 0) {
        x = 0;
        y = 1;
        return b;
    }

    int x1, y1;
    int gcd = extended_euclidean(b % a, a, x1, y1);

    // Update x and y using results of
    // recursive call
    x = y1 - (b / a) * x1;
    y = x1;
    return gcd;
}

int mod_inverse(int a, int mod)
{
    int x, y;
    int res = extended_euclidean(a, mod, x, y);
    if (res != 1) return -1;
    else return x;
}

void get_random_K(Matrix2x2 &P, Matrix2x2 &D, Matrix2x2 &P_inverse, Matrix2x2 &K, int &attempt)
{
    attempt++;

    // Generate P
    P.a = rand() % 26;
    P.b = rand() % 26;
    P.c = rand() % 26;
    P.d = rand() % 26;

    int det_P = (P.det() % 26 + 26) % 26;
    if (det_P == 13 || det_P % 2 == 0) {
        std::cout << "SALAH P" << std::endl;
        return get_random_K(P, D, P_inverse, K, attempt);
    }

    // Generate D
    int d1 = rand() % 13;
    int d2 = rand() % 12;
    if (d2 >= d1) d2++;
    if (rand() % 2) {
        d1 = d1 * 2;
        d2 = d2 * 2;
    }
    else {
        d1 = d1 * 2 + 1;
        d2 = d2 * 2 + 1;
    }

    D = Matrix2x2(d1, 0, 0, d2);

    // Generate P^-1
    P_inverse = P.adjoint().multiply(mod_inverse(det_P, 26)).mod(26);
    K = P.multiply(D).mod(26).multiply(P_inverse).mod(26);

    int det_K = (K.det() % 26 + 26) % 26;
    if (det_K == 13 || det_K % 2 == 0) {
        std::cout << "SALAH K" << std::endl;
        return get_random_K(P, D, P_inverse, K, attempt);
    }
}

void diagonalize_K(Matrix2x2 K, Matrix2x2 &P, Matrix2x2 &D, Matrix2x2 &P_inverse)
{
    int discriminant = (K.trace() * K.trace() - 4 * K.det()) % 13;
    int sqrt_discriminant;
    switch (discriminant) {
        case 1:
            sqrt_discriminant = 1;
            break;
        case 3:
            sqrt_discriminant = 4;
            break;
        case 4:
            sqrt_discriminant = 2;
            break;
        case 9:
            sqrt_discriminant = 3;
            break;
        case 10:
            sqrt_discriminant = 6;
            break;
        case 12:
            sqrt_discriminant = 5;
            break;
        default:
            sqrt_discriminant = 0;
            break;
    }

    int eigen_1 = (K.trace() + sqrt_discriminant) * 7 % 13;
    int eigen_2 = ((K.trace() - sqrt_discriminant) % 13 + 13) * 7 % 13;
    if ((eigen_1 * eigen_1 - K.trace() * eigen_1 + K.det()) % 26 != 0) {
        eigen_1 += 13;
    }
    if ((eigen_2 * eigen_2 - K.trace() * eigen_2 + K.det()) % 26 != 0) {
        eigen_2 += 13;
    }

    P.c = 1;
    P.a = (K.data[0][1] * P.c * mod_inverse((eigen_1 - K.data[0][0]) % 26 + 26, 26) % 26 + 26) % 26;
    P.b = 1;
    P.d = (K.data[0][1] * P.b * mod_inverse((eigen_2 - K.data[0][0]) % 26 + 26, 26) % 26 + 26) % 26;

    D = Matrix2x2(eigen_1, 0, 0, eigen_2);

    P_inverse = P.adjoint().multiply(mod_inverse(P.det(), 26)).mod(26);
}
