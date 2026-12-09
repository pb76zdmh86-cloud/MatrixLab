#include "Matrix.h"
#include <stdexcept>

Matrix::Matrix(std::size_t rows, std::size_t cols)
    : rows_(rows),
      cols_(cols),
      data_(rows * cols, 0.0)
{
}

double Matrix::at(std::size_t row, std::size_t col) const
{
    if (row >= rows_ || col >= cols_) {
        throw std::out_of_range("Matrix index out of range");
    }
    else{
        const std::size_t index= row * cols_ + col;
        return data_[index];
    }
}

void Matrix::set(std::size_t row, std::size_t col, double value)
{
    if (row >= rows_ || col >= cols_) {
        throw std::out_of_range("Matrix index out of range");
    }
    else{
        const std::size_t index= row * cols_ + col;
         data_[index] = value;
    }
}

Matrix Matrix::add(const Matrix& other) const
{
    if (rows_ != other.rows_ || cols_ != other.cols_) {
        throw std::invalid_argument("Matrix sizes must match");
    }

    Matrix result(rows_, cols_);

    for (std::size_t index = 0; index < data_.size(); ++index) {
        result.data_[index] = data_[index] + other.data_[index];
    }

    return result;
}
