#include "Matrix.h"
#include "LinearSystemSolver.h"
#include <cassert>
#include <cmath>
#include <stdexcept>

int main()
{
    Matrix matrix(2, 3);
    assert(matrix.at(1, 2) == 0.0);
    matrix.set(1,2, 7.5);
    assert(matrix.at(1,2)==7.5);
    assert(matrix.at(1, 1) == 0.0);

    Matrix a(1, 2);
    Matrix b(1, 2);

    a.set(0, 0, 2.0);
    a.set(0, 1, 3.0);
    b.set(0, 0, 4.0);
    b.set(0, 1, 5.0);

    const Matrix sum = a.add(b);
    assert(sum.at(0,0)==6.0);
    assert(sum.at(0,1)==8.0);

    const Matrix subtract = a.subtract(b);
    assert(subtract.at(0,0)==-2.0);
    assert(subtract.at(0,1)==-2.0);

    const Matrix scale = a.scale(-2.0);
    assert(scale.at(0,0)==-4.0);
    assert(scale.at(0,1)==-6.0);

    const Matrix transposed = a.transpose();
    assert(transposed.at(0, 0)==2.0);
    assert(transposed.at(1, 0)==3.0);

    Matrix right(2, 2);
    right.set(0, 0, 4.0);
    right.set(0, 1, 1.0);
    right.set(1, 0, 5.0);
    right.set(1, 1, 2.0);

    const Matrix product = a.multiply(right);
    assert(product.at(0, 0) == 23.0);
    assert(product.at(0, 1) == 8.0);

    const Matrix wrongShape(2, 1);
    bool rejected = false;

    try {
        a.add(wrongShape);
        } catch (const std::invalid_argument&) {
     rejected = true;
    }

    assert(rejected);

    Matrix coefficients(2, 2);
    coefficients.set(0, 0, 1.0);
    coefficients.set(0, 1, 2.0);
    coefficients.set(1, 0, 2.0);
    coefficients.set(1, 1, 3.0);

    const std::vector<double> solution = solve(coefficients, {5.0, 8.0});

    assert(solution.size() == 2);
    assert(std::fabs(solution[0] - 1.0) < 1e-12);
    assert(std::fabs(solution[1] - 2.0) < 1e-12);

}
