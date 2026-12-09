#include "Matrix.h"
#include <cassert>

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

}