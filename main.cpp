#include "includes/matrix.hpp"
#include "includes/hill-cipher.hpp"
#include <iostream>
#include <random>
using namespace std;

void init() {
    srand(time(NULL));
}

int main()
{
    init();

    int percobaan = 1;
    Matrix2x2 P, D, P_inverse, K;
    get_random_K(P, D, P_inverse, K, percobaan);
    
    int total_percobaan = 0;
    for (int i = 0; i < 1; i++) {
        percobaan = 1;
        get_random_K(P, D, P_inverse, K, percobaan);
        total_percobaan += percobaan;
    }
    cout << "Rata-rata percobaan: " << total_percobaan / 10000.0 << endl;
    
    cout << "Generated P: " << endl;
    P.print();
    cout << "Generated D: " << endl;
    D.print();
    cout << "Generated P_inverse: " << endl;
    P_inverse.print();
    cout << "K: " << endl;
    K.print();

    // K = Matrix2x2(19,8,10,21);
    cout << mod_inverse(2, 13) << endl;
    diagonalize_K(K, P, D, P_inverse);

    cout << "P Diagonalisasi: " << endl;
    P.print();
    cout << "D Diagonalisasi: " << endl;
    D.print();
    cout << "P_inverse Diagonalisasi: " << endl;
    P_inverse.print();

    cout << "K Test" << endl;
    P.multiply(P_inverse).mod(26).print();
    P.multiply(D).multiply(P_inverse).mod(26).print();

    // cout << hill_cipher_string("AKU SEORANG KAPITEN", K, 3);

    return 0;
}