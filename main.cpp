#include "includes/matrix.hpp"
#include <iostream>
#include <random>
using namespace std;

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

void get_random_K(Matrix2x2 &P, Matrix2x2 &D, Matrix2x2 &P_inverse, Matrix2x2 &K, int &percobaan)
{
    percobaan++;

    // Generate P
    P.a = rand() % 26;
    P.b = rand() % 26;
    P.c = rand() % 26;
    P.d = rand() % 26;

    int det_P = (P.det() % 26 + 26) % 26;
    if (det_P == 13 || det_P % 2 == 0) return get_random_K(P, D, P_inverse, K, percobaan);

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
    if (det_K == 13 || det_P % 2 == 0) return get_random_K(P, D, P_inverse, K, percobaan);
}
int main()
{
    srand(time(NULL));
    cout << "Hello" << endl;
    int percobaan = 1;
    Matrix2x2 P, D, P_inverse, K;
    get_random_K(P, D, P_inverse, K, percobaan);
    
    int total_percobaan = 0;
    for (int i = 0; i < 10000; i++) {
        percobaan = 1;
        get_random_K(P, D, P_inverse, K, percobaan);
        total_percobaan += percobaan;
    }
    cout << "Rata-rata percobaan: " << total_percobaan / 1000.0 << endl;
    
    cout << "P: " << endl;
    P.print();
    cout << "D: " << endl;
    D.print();
    cout << "P_inverse: " << endl;
    P_inverse.print();
    cout << "K: " << endl;
    K.print();

    return 0;
}