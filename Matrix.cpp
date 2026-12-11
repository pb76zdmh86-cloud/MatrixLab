#include "Matrix.h"
#include <stdexcept>
#include <utility>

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

Matrix Matrix::subtract(const Matrix& other) const 
{
    if (rows_ != other.rows_ || cols_ != other.cols_) {
        throw std::invalid_argument("Matrix sizes must match");
    }

    Matrix result(rows_, cols_);

    for (std::size_t index = 0; index < data_.size(); ++index) {
        result.data_[index] = data_[index] - other.data_[index];
    }

    return result;
}

Matrix Matrix::scale(double factor) const
{
    Matrix result(rows_, cols_);

    for (std::size_t index = 0; index < data_.size(); ++index) {
        result.data_[index] = data_[index] * factor; 
    }

    return result;
}

Matrix Matrix::transpose() const
{
    Matrix result(cols_, rows_);

    for (std::size_t row = 0; row < rows_; ++row) {
        for (std::size_t col = 0; col < cols_; ++col) {
            result.set(col, row, at(row, col));
        }
    }

    return result;
}

Matrix Matrix::multiply(const Matrix& other) const
{
    if (cols_ != other.rows_) {
        throw std::invalid_argument("Matrix sizes do not match for multiplication");
    }

    Matrix result(rows_, other.cols_);

    for (std::size_t row = 0; row < rows_; ++row) {
        for (std::size_t col = 0; col < other.cols_; ++col) {
            double sum = 0.0;

            for (std::size_t k = 0; k < cols_; ++k) {
                sum += at(row, k) * other.at(k, col);
            }

            result.set(row, col, sum);
        }
    }

    return result;
}

void Matrix::swapRows(std::size_t first, std::size_t  second)
{
    if (first >= rows_ || second >= rows_) {
        throw std::out_of_range("Matrix row index out of range");
    }

    for (std::size_t col = 0; col < cols_; ++col) {
        const std::size_t firstIndex = first * cols_ + col;
        const std::size_t secondIndex = second * cols_ + col;

        std::swap(data_[firstIndex], data_[secondIndex]);
    }

}

std::size_t Matrix::rows() const
{
    return rows_;
}

std::size_t Matrix::cols() const
{
    return cols_;
}   
