//  main.cpp (MatrixRangCalc.cpp)
//  MatrixRangCalc
//
//  Copyright (C) 2026 Alexander Sharzhukov
//
//  This program is free software: you can redistribute it and/or modify
//  it under the terms of the GNU General Public License as published by
//  the Free Software Foundation, either version 3 of the License, or
//  (at your option) any later version.
//
//  This program is distributed in the hope that it will be useful,
//  but WITHOUT ANY WARRANTY; without even the implied warranty of
//  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
//  GNU General Public License for more details.
//
//  You should have received a copy of the GNU General Public License
//  along with this program.  If not, see <https://www.gnu.org/licenses/>.
#include <array>
#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <random>
#include <string_view>
#include <utility>

using Matrix = std::array<std::array<double, 3>, 3>;
constexpr double eps = 1e-9;

int matrixRank(Matrix matrix) {
    int pivotRow = 0;
    for (int col = 0; col < 3 && pivotRow < 3; ++col) {
        int best = pivotRow;
        for (int row = pivotRow + 1; row < 3; ++row) {
            if (std::abs(matrix[row][col]) > std::abs(matrix[best][col])) {
                best = row;
            }
        }
        // An empty column does not consume a row.
        if (std::abs(matrix[best][col]) < eps) continue;
        std::swap(matrix[pivotRow], matrix[best]);
        for (int row = pivotRow + 1; row < 3; ++row) {
            const double factor = matrix[row][col] / matrix[pivotRow][col];
            for (int j = col; j < 3; ++j) {
                matrix[row][j] -= factor * matrix[pivotRow][j];
            }
        }
        ++pivotRow;
    }
    return pivotRow;
}

double determinant(const Matrix& m) {
    return m[0][0] * (m[1][1] * m[2][2] - m[1][2] * m[2][1])
         - m[0][1] * (m[1][0] * m[2][2] - m[1][2] * m[2][0])
         + m[0][2] * (m[1][0] * m[2][1] - m[1][1] * m[2][0]);
}

void printResult(std::string_view title, const Matrix& matrix) {
    std::cout << title << '\n';
    for (const auto& row : matrix) {
        for (double value : row) std::cout << std::setw(11) << value;
        std::cout << '\n';
    }
    const double det = determinant(matrix);
    std::cout << "Ранг: " << matrixRank(matrix)
              << " | Определитель: " << (std::abs(det) < eps ? 0.0 : det)
              << " | Объём: " << (std::abs(det) < eps ? 0.0 : std::abs(det)) << '\n';
}

bool selfTest() {
    const Matrix identity{{{1, 0, 0}, {0, 1, 0}, {0, 0, 1}}};
    const Matrix skippedColumn{{{0, 1, 0}, {0, 1, 0}, {0, 0, 0}}};
    const Matrix dependent{{{1, 0, 0}, {0, 1, 0}, {1, 1, 0}}};
    const Matrix swapped{{{0, 1, 0}, {1, 0, 0}, {0, 0, 1}}};
    return matrixRank(Matrix{}) == 0
        && matrixRank(skippedColumn) == 1
        && matrixRank(dependent) == 2
        && matrixRank(identity) == 3
        && matrixRank(swapped) == 3
        && determinant(identity) == 1
        && determinant(dependent) == 0
        && determinant(swapped) == -1;
}

int main(int argc, char* argv[]) {
    if (argc == 2 && std::string_view(argv[1]) == "--self-test") {
        if (!selfTest()) {
            std::cerr << "Проверка ранга и определителя не прошла.\n";
            return EXIT_FAILURE;
        }
        std::cout << "Проверка ранга и определителя пройдена.\n";
        return EXIT_SUCCESS;
    }
    if (argc != 1) {
        std::cerr << "Использование: matrix-rank [--self-test]\n";
        return EXIT_FAILURE;
    }
    std::mt19937 generator(std::random_device{}());
    std::uniform_real_distribution<double> random(-1.0, 1.0);
    Matrix matrix{};
    do {
        for (auto& row : matrix) {
            for (double& value : row) value = random(generator);
        }
    } while (matrixRank(matrix) != 3 || std::abs(determinant(matrix)) < eps);

    std::cout << std::setprecision(5);
    printResult("Исходные векторы:", matrix);
    for (int col = 0; col < 3; ++col) matrix[2][col] = matrix[0][col] + matrix[1][col];
    printResult("После замены v3 = v1 + v2:", matrix);
    return EXIT_SUCCESS;
}
