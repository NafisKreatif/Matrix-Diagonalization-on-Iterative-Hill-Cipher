#ifndef __MATRIX_HPP
#define __MATRIX_HPP

class Matrix2x2 {
private:
public:
    union {
        int data[2][2];
        struct {
            int a, b, c, d;
        };
    };

    Matrix2x2();
    Matrix2x2(int data[2][2]);
    Matrix2x2(int a, int b, int c, int d);

    static Matrix2x2 one();
    static Matrix2x2 zero();

    Matrix2x2 add(Matrix2x2 other);
    Matrix2x2 multiply(int k);
    Matrix2x2 multiply(Matrix2x2 other);
    Matrix2x2 mod(int mod);

    int det();
    int trace();
    Matrix2x2 adjoint();

    void print();
};


#endif