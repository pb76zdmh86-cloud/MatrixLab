#pragma once
#include <cstddef>
#include <vector>

class Matrix{
    
    public:

        double at(std::size_t row, std::size_t col) const;
        void set(std::size_t row, std::size_t col, double value);
        Matrix add(const Matrix& other) const;
        Matrix subtract(const Matrix& other) const;
        Matrix scale(double factor) const;
        Matrix transpose() const;
        Matrix multiply(const Matrix& other) const;
        void swapRows(std::size_t first, std::size_t second);
        std::size_t rows() const;
        std::size_t cols() const;


        Matrix(std::size_t rows, std::size_t cols);
    
        private:
        std::size_t rows_;
        std::size_t cols_;
        std::vector<double> data_;
};