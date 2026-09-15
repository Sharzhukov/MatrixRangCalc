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

#include <iostream>
#include <math.h>
#include <array>
#include <iomanip>
#include <string>
#include <random>
#include <utility>

void matrixPrint(std::array<std::array<double, 3>, 3> arr, std::string comments);

// rotate symbol
std::array<std::array<double, 3>, 3> matrixRotate(std::array<std::array<double, 3>, 3> arr, int row) {
    if (arr[row][row] < 0) {
        for (std::array<double, 3>::iterator it = arr[row].begin(); it != arr[row].end(); it++) {
            (*it) = ((*it) * (-1));
        }
    }
    return arr;
}

std::array<std::array<double, 3>, 3> matrixColibrate(std::array<std::array<double, 3>, 3> arr) {
    for (std::array<std::array<double, 3>, 3>::iterator itI = arr.begin(); itI != arr.end(); itI++) {
        for (std::array<double, 3>::iterator itJ = itI->begin(); itJ != itI->end(); itJ++) {
            if ((*itJ) < 1e-9 && (*itJ) > -1e-9) { (*itJ) = 0; }
        }
    }
    return arr;
}

void matrixPrint(std::array<std::array<double, 3>, 3> arr, std::string comments) {
    arr = matrixColibrate(arr);
    std::cout << "comments: " << comments << std::endl;
    for (std::array<std::array<double, 3>, 3>::iterator itI = arr.begin(); itI != arr.end(); itI++) {
        for (std::array<double, 3>::iterator itJ = itI->begin(); itJ != itI->end(); itJ++) {
            std::cout << std::setw(10) << std::setprecision(3) << (*itJ) << "\t";
        }
        std::cout << std::endl;
    }
}

// find rang for matrix
std::array<std::array<double, 3>, 3> matrixLine(std::array<std::array<double, 3>, 3> arr) {
    for (int j = 0; j < 3; j++) {
        arr = matrixRotate(arr, j);

        if (fabs(arr[j][j]) < 1e-9) {
            for (int k = j + 1; k < 3; k++) {
                if (fabs(arr[k][j]) > 1e-9) {
                    std::swap(arr[j], arr[k]);
                    arr = matrixRotate(arr, j);
                    break;
                }
            }
        }

        if (fabs(arr[j][j]) < 1e-9) { continue; }

        for (std::array<std::array<double, 3>, 3>::iterator itI = (arr.begin() + (j + 1)); itI != arr.end(); itI++) {
            double k = ((*itI)[j]) / (arr[j][j]);
            int i = 0;
            for (std::array<double, 3>::iterator itJ = itI->begin(); itJ != itI->end(); itJ++, i++) {
                (*itJ) = ((*itJ) - (arr[j][i] * k));
            }
            matrixPrint(arr, "r" + std::to_string(j + 2) + " - (r" + std::to_string(j + 1) + " * " + std::to_string(k) + ")");
        }
    }
    return arr;
}

// calc matrix rang
int matrixRang(std::array<std::array<double, 3>, 3> arr) {
    int rang = 0;
    for (std::array<std::array<double, 3>, 3>::iterator itI = arr.begin(); itI != arr.end(); itI++) {
        bool lineNull = false;
        for (std::array<double, 3>::iterator itJ = itI->begin(); itJ != itI->end(); itJ++) {
            if (fabs(*itJ) > 1e-9) { lineNull = true; break; }
        }
        if (lineNull) { rang++; }
    }
    return rang;
}

int main(int argc, const char * argv[]) {
    std::random_device randDevice;
    std::mt19937 gen(randDevice());
    std::uniform_real_distribution<double> randNum(-1.0, 1.0);

    // Create and init matrix 3x3
    std::array<std::array<double, 3>, 3> matrix{std::array<double, 3>{}};
    for (std::array<std::array<double, 3>, 3>::iterator itI = matrix.begin(); itI != matrix.end(); itI++) {
        for (std::array<double, 3>::iterator itJ = itI->begin(); itJ != itI->end(); itJ++) {
            (*itJ) = randNum(gen);
        }
    }

    matrixPrint(matrix, "random matrix 3x3");

    int mrang = matrixRang(matrixLine(matrix));
    std::cout << "Rang: " << mrang << std::endl;

    if (mrang == 3) {
        std::cout << "Векторы линейно независимы." << std::endl;
    } else {
        std::cout << "Векторы линейно зависимы." << std::endl;
    }

    return EXIT_SUCCESS;
}
