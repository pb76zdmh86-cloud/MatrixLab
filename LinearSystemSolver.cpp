#include "LinearSystemSolver.h"
#include <stdexcept>
#include <vector>
#include <cmath>

Matrix makeAugmented(const Matrix& a, const std::vector<double>& b)
{
    if (b.size() != a.rows()) {
        throw std::invalid_argument("One right-hand value is required per row");
    }

    Matrix result(a.rows(), a.cols() + 1);

    for (std::size_t row = 0; row < a.rows(); ++row) {
        for (std::size_t col = 0; col < a.cols(); ++col) {
            result.set(row, col, a.at(row, col));
        }

       result.set(row, a.cols(), b[row]);
    }

    return result;
}

std::size_t findPivotRow(const Matrix& matrix, std::size_t startRow, std::size_t col)
{
    std::size_t bestRow = startRow;

    for (std::size_t row = startRow + 1; row < matrix.rows(); ++row) {
        if (std::fabs(matrix.at(row,col)) > std::fabs(matrix.at(bestRow,col))){
            bestRow=row;
        }
        
    }

    return bestRow;
}

void eliminateColumn(Matrix& matrix, std::size_t pivotRow, std::size_t col)
{
    const std::size_t bestRow = findPivotRow(matrix, pivotRow, col);
    const double pivot = matrix.at(bestRow, col);
    if (pivot == 0.0) {
        return;
    }

    if (bestRow != pivotRow) {
        matrix.swapRows(pivotRow, bestRow);
    }

    for (std::size_t row = pivotRow + 1; row < matrix.rows(); ++row) {
        const double factor = matrix.at(row, col) / pivot;
        for (std::size_t j = col; j < matrix.cols(); ++j) {
            matrix.set(row,j,matrix.at(row,j)-factor*matrix.at(pivotRow,j));
        }
    }
}

void forwardEliminate(Matrix& augmented)
{
    for (std::size_t step = 0; step < augmented.rows(); ++step) {
        eliminateColumn(augmented, step, step);
    }
}

std::vector<double> backSubstitute(const Matrix& augmented)
{
    const std::size_t n = augmented.rows();
    std::vector<double> solution(n, 0.0);

    for (std::size_t remaining = n; remaining > 0; --remaining) {
        const std::size_t row = remaining - 1;
        double rhs = augmented.at(row, n);
        const double pivot = augmented.at(row, row);

        if (pivot == 0.0) {
            throw std::domain_error("Zero pivot during back substitution");
        }

        for (std::size_t col = row + 1; col < n; ++col) {
            rhs -= augmented.at(row, col) * solution[col];
        }

        solution[row] = rhs / pivot;
    }

    return solution;
}

std::vector<double> solve(const Matrix& a, const std::vector<double>& b)
{
    if (a.rows() == 0 || a.rows() != a.cols()) {
        throw std::invalid_argument("Expected a non-empty square matrix");
    }

    Matrix augmented = makeAugmented(a, b);
    forwardEliminate(augmented);
    return backSubstitute(augmented);
}
