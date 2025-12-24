#include "matrix.hpp"
#include <iostream>

Matrix2x2::Matrix2x2()
{
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            data[i][j] = 0;
        }
    }
}

Matrix2x2::Matrix2x2(int data[2][2])
{
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            this->data[i][j] = data[i][j];
        }
    }
}

Matrix2x2::Matrix2x2(int a, int b, int c, int d)
{
    this->a = a;
    this->b = b;
    this->c = c;
    this->d = d;
}

Matrix2x2 Matrix2x2::one()
{
    return Matrix2x2(1, 0, 0, 1);
}

Matrix2x2 Matrix2x2::zero()
{
    return Matrix2x2(0, 0, 0, 0);
}

Matrix2x2 Matrix2x2::add(Matrix2x2 other)
{
    int res[2][2] = {{0, 0}, {0, 0}};
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            res[i][j] = data[i][j] + other.data[i][j];
        }
    }

    return Matrix2x2(res);
}

Matrix2x2 Matrix2x2::multiply(int k)
{
    int res[2][2] = {{0, 0}, {0, 0}};
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            res[i][j] = data[i][j] * k;
        }
    }

    return Matrix2x2(res);
}

Matrix2x2 Matrix2x2::multiply(Matrix2x2 other)
{
    int res[2][2] = {{0, 0}, {0, 0}};
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            for (int k = 0; k < 2; k++) {
                res[i][k] += data[i][j] * other.data[j][k];
            }
        }
    }

    return Matrix2x2(res);
}

Matrix2x2 Matrix2x2::mod(int mod)
{
    int res[2][2] = {{0, 0}, {0, 0}};
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            res[i][j] = (data[i][j] % mod + mod) % mod;
        }
    }

    return Matrix2x2(res);
}

int Matrix2x2::det()
{
    return a * d - b * c;
}

int Matrix2x2::trace()
{
    return a + d;
}

Matrix2x2 Matrix2x2::adjoint()
{
    return Matrix2x2(d, -b, -c, a);
}

void Matrix2x2::print() {
    for (int i = 0; i < 2; i++) {
        std::cout << "[";
        for (int j = 0; j < 2; j++) {
            std::cout << data[i][j];
            if (j < 1) std::cout << ' ';
        }
        std::cout << "]" << std::endl;
    }
}