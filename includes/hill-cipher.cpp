#include "hill-cipher.hpp"
#include "matrix.hpp"
#include <iostream>
#include <random>

// ax + by = gcd(a, b)
int extended_euclidean(int a, int b, int &x, int &y)
{
    if (a == 0) {
        x = 0;
        y = 1;
        return b;
    }

    int x1, y1;
    int gcd = extended_euclidean(b % a, a, x1, y1);

    x = y1 - (b / a) * x1;
    y = x1;
    return gcd;
}

int mod_inverse(int a, int mod)
{
    int x, y;
    int res = extended_euclidean(a, mod, x, y);
    if (res != 1) return -1;
    else return (x + mod) % mod;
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
    d1 = d1 * 2 + 1;
    d2 = d2 * 2 + 1;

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
    K = K.mod(26);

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

    // Hitung nilai eigen
    int eigen_1 = (K.trace() + sqrt_discriminant) * 7 % 13;
    int eigen_2 = ((K.trace() - sqrt_discriminant) % 13 + 13) * 7 % 13;
    if ((eigen_1 * eigen_1 - K.trace() * eigen_1 + K.det()) % 26 != 0) {
        eigen_1 += 13;
    }
    if ((eigen_2 * eigen_2 - K.trace() * eigen_2 + K.det()) % 26 != 0) {
        eigen_2 += 13;
    }

    // Hitung vektor basis eigen
    int k11 = ((K.data[0][0] - eigen_1) % 26 + 26) % 26;
    int k12 = K.data[0][1];
    int k21 = ((K.data[1][0] - eigen_1) % 26 + 26) % 26;
    int k22 = K.data[1][1];

    if (k12 == 0) {
        k12 = (k12 + k22) % 26;
        k11 = (k11 + k21) % 26;
    }

    std::cout << k11 << ' ' << k12 << std::endl;
    if (k11 % 2 == 0 && k12 % 2 == 0) {
        while (k11 % 2 == 0 && k12 % 2 == 0) {
            k11 /= 2;
            k12 /= 2;
        }
        std::cout << k11 << ' ' << k12 << std::endl;
        P.c = 1;
        P.a = (P.c * -k12 * mod_inverse(k11, 13) % 13 + 13) % 13;
    }
    else {
        if (k11 % 2 == 1) {
            P.c = 1;
            P.a = (P.c * -k12 * mod_inverse(k11, 26) % 26 + 26) % 26;
        }
        else if (k12 % 2 == 1) {
            P.a = 1;
            P.c = (P.a * -k11 * mod_inverse(k12, 26) % 26 + 26) % 26;
        }
    }

    k11 = ((K.data[0][0] - eigen_2) % 26 + 26) % 26;
    k12 = K.data[0][1];
    k21 = ((K.data[1][0] - eigen_2) % 26 + 26) % 26;
    k22 = K.data[1][1];

    if (k12 == 0) {
        k12 = (k12 + k22) % 26;
        k11 = (k11 + k21) % 26;
    }

    std::cout << k11 << ' ' << k12 << std::endl;
    if (k11 % 2 == 0 && k12 % 2 == 0) {
        while (k11 % 2 == 0 && k12 % 2 == 0) {
            k11 /= 2;
            k12 /= 2;
        }

        P.d = 1;
        P.b = (P.d * -k12 * mod_inverse(k11, 13) % 13 + 13) % 13;
        if (P.det() % 2 == 0) {
            P.b += 13;
        }
    }
    else {
        if (k11 % 2 == 1) {
            P.d = 1;
            P.b = (P.d * -k12 * mod_inverse(k11, 26) % 26 + 26) % 26;
            if (P.det() % 2 == 0) {
                P.b += 13;
            }
        }
        else if (k12 % 2 == 1) {
            P.b = 1;
            P.d = (P.b * -k11 * mod_inverse(k12, 26) % 26 + 26) % 26;
            if (P.det() % 2 == 0) {
                P.d += 13;
            }
        }
    }

    D = Matrix2x2(eigen_1, 0, 0, eigen_2);

    P_inverse = P.adjoint().multiply(mod_inverse(P.det(), 26)).mod(26);
}

std::pair<char, char> hill_cipher_pair(std::pair<char, char> Tp, Matrix2x2 K, int k)
{
    Matrix2x2 KK = Matrix2x2::one();
    for (int i = 0; i < k; i++) {
        KK = KK.multiply(K);
    }

    int temp1 = 'A' <= Tp.first && Tp.first <= 'Z' ? 'A' : 'a';
    int temp2 = 'A' <= Tp.second && Tp.second <= 'Z' ? 'A' : 'a';
    int c1 = Tp.first - temp1; 
    int c2 = Tp.second - temp2;
    int r1 = (c1 * KK.data[0][0] + c2 * KK.data[0][1]) % 26 + temp1;
    int r2 = (c2 * KK.data[1][0] + c2 * KK.data[1][1]) % 26 + temp2;
    return {r1, r2};
}

std::string hill_cipher_string(std::string Tp, Matrix2x2 K, int k)
{
    Matrix2x2 KK = Matrix2x2::one();
    for (int i = 0; i < k; i++) {
        KK = KK.multiply(K);
    }

    std::string Tc;
    int i = 0, j = 0;
    while (j < Tp.length()) {
        while (Tp[i] == ' ' && i <= j) {
            i++;
            Tc.push_back(' ');
        }
        j = i + 1;
        while (Tp[j] == ' ' && j < Tp.size()) {
            j++;
        }
        // std::cout << "a";

        if (j == Tp.size()) {
            int temp1 = 'A' <= Tp[i] && Tp[i] <= 'Z' ? 'A' : 'a';
            int c1 = Tp[i] - temp1; 
            int c2 = Tp.size() % 26;
            int r1 = (c1 * KK.data[0][0] + c2 * KK.data[0][1]) % 26 + temp1;
            Tc.push_back(r1);
        }
        else {
            int temp1 = 'A' <= Tp[i] && Tp[i] <= 'Z' ? 'A' : 'a';
            int temp2 = 'A' <= Tp[j] && Tp[j] <= 'Z' ? 'A' : 'a';
            int c1 = Tp[i] - temp1; 
            int c2 = Tp[j] - temp2;
            int r1 = (c1 * KK.data[0][0] + c2 * KK.data[0][1]) % 26 + temp1;
            int r2 = (c2 * KK.data[1][0] + c2 * KK.data[1][1]) % 26 + temp2;
            Tc.push_back(r1);
            Tc.push_back(r2);
        }
    }
    
    return Tc;
}