#include "matrix.hpp"
#include <iostream>
#include <iomanip>
#include <cmath>

using namespace std;

int main() {
    cout << "\n";
    cout << "РЕШЕНИЕ СЛАУ МЕТОДОМ LU-РАЗЛОЖЕНИЯ\n";
    cout << "ε = 10^-3\n\n";
    
    Matrix system(4);
    
    double A[4][4] = {
        {1.25, -0.04, 0.21, -1.16},
        {0.25, -1.23, -1.14, -0.09},
        {-0.21, -1.14, 0.8, -0.13},
        {0.15, -1.31, 0.06, -1.09}
    };
    
    double b[4] = {-1.24, -1.09, 2.56, 1.25};
    
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            system.setCoefficient(i, j, A[i][j]);
        }
        system.setRHS(i, b[i]);
    }
    
    system.printSystem();
    
    vector<double> x = system.solve();
    
    if (!x.empty()) {
        system.printSolution(x);
        
        double det = system.calculateDeterminant();
        cout << "Определитель: " << fixed << setprecision(6) << det << "\n";
        
        cout << "\nПРОВЕРКА:\n";
        for (int i = 0; i < 4; i++) {
            double sum = 0.0;
            for (int j = 0; j < 4; j++) {
                sum += A[i][j] * x[j];
            }
            cout << "Ур" << i+1 << ": " << sum << " = " << b[i] << "\n";
        }
    }
    
    return 0;
}