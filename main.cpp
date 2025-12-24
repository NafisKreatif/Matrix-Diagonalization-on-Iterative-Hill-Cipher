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

    diagonalize_K(K, P, D, P_inverse);

    cout << "P Diagonalisasi: " << endl;
    P.print();
    cout << "D Diagonalisasi: " << endl;
    D.print();
    cout << "P_inverse Diagonalisasi: " << endl;
    P_inverse.print();

    return 0;
}