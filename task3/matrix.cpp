#include "matrix.hpp"
#include <iomanip>
#include <cmath>

using namespace std;

Matrix::Matrix(int size) : n(size) {
    A.assign(n, vector<double>(n, 0.0));
    b.assign(n, 0.0);
    L.assign(n, vector<double>(n, 0.0));
    U.assign(n, vector<double>(n, 0.0));
}

void Matrix::setCoefficient(int i, int j, double value) {
    A[i][j] = value;
}

void Matrix::setRHS(int i, double value) {
    b[i] = value;
}

void Matrix::printSystem() {
    cout << "СИСТЕМА ЛИНЕЙНЫХ УРАВНЕНИЙ\n";
    
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cout << showpos << fixed << setprecision(2) << A[i][j];
            cout << "x" << j+1 << " ";
        }
        cout << "= " << b[i] << endl;
        cout << noshowpos;
    }
    cout << endl;
}

void Matrix::printSolution(const vector<double>& x) {

    cout << "РЕШЕНИЕ СИСТЕМЫ\n";

    
    for (int i = 0; i < n; i++) {
        cout << "x" << i+1 << " = " << fixed << setprecision(6) << x[i] << endl;
    }
    cout << endl;
}

bool Matrix::luDecompose() {
    // Инициализация L и U
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            L[i][j] = (i == j) ? 1.0 : 0.0;
            U[i][j] = 0.0;
        }
    }
    
    // LU-разложение по формулам Краута
    for (int i = 0; i < n; i++) {
        // Вычисление U[i][j] для j >= i
        for (int j = i; j < n; j++) {
            double sum = 0.0;
            for (int k = 0; k < i; k++) {
                sum += L[i][k] * U[k][j];
            }
            U[i][j] = A[i][j] - sum;
        }
        
        // Проверка на ноль
        if (fabs(U[i][i]) < 1e-12) {
            cout << "Ошибка: нулевой диагональный элемент U[" << i << "][" << i << "]\n";
            return false;
        }
        
        // Вычисление L[j][i] для j > i
        for (int j = i + 1; j < n; j++) {
            double sum = 0.0;
            for (int k = 0; k < i; k++) {
                sum += L[j][k] * U[k][i];
            }
            L[j][i] = (A[j][i] - sum) / U[i][i];
        }
    }
    
    return true;
}

vector<double> Matrix::solveForward() {
    vector<double> y(n, 0.0);
    
    // Ly = b
    for (int i = 0; i < n; i++) {
        double sum = 0.0;
        for (int j = 0; j < i; j++) {
            sum += L[i][j] * y[j];
        }
        y[i] = b[i] - sum;
    }
    
    return y;
}

vector<double> Matrix::solveBackward(const vector<double>& y) {
    vector<double> x(n, 0.0);
    
    // Ux = y
    for (int i = n - 1; i >= 0; i--) {
        double sum = 0.0;
        for (int j = i + 1; j < n; j++) {
            sum += U[i][j] * x[j];
        }
        x[i] = (y[i] - sum) / U[i][i];
    }
    
    return x;
}

vector<double> Matrix::solve() {

    cout << "LU-РАЗЛОЖЕНИЕ\n";
    
    if (!luDecompose()) {
        cout << "LU-разложение невозможно!\n";
        return vector<double>();
    }
    
    // Вывод матриц L и U
    cout << "\nМатрица L (нижняя треугольная):\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cout << fixed << setprecision(4) << L[i][j] << "\t";
        }
        cout << endl;
    }
    
    cout << "\nМатрица U (верхняя треугольная):\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cout << fixed << setprecision(4) << U[i][j] << "\t";
        }
        cout << endl;
    }
    
    // Прямой ход: решение Ly = b
    vector<double> y = solveForward();
    cout << "\nПромежуточный вектор y (решение Ly = b):\n";
    for (int i = 0; i < n; i++) {
        cout << "y" << i+1 << " = " << fixed << setprecision(6) << y[i] << endl;
    }
    
    // Обратный ход: решение Ux = y
    vector<double> x = solveBackward(y);
    
    return x;
}

double Matrix::calculateDeterminant() {
    double det = 1.0;
    for (int i = 0; i < n; i++) {
        det *= U[i][i];
    }
    return det;
}