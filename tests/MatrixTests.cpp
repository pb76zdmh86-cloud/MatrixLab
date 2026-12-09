#include "Matrix.h"
#include <cassert>

int main()
{
    Matrix matrix(2, 3);
    assert(matrix.at(1, 2) == 0.0);
    matrix.set(1,2, 7.5);
    assert(matrix.at(1,2)==7.5);
    assert(matrix.at(1, 1) == 0.0);

}