#ifndef MATRIX_HPP
#define MATRIX_HPP

#include <vector>
#include <iostream>

class Matrix {
private:
    int n;
    std::vector<std::vector<double>> A;
    std::vector<double> b;
    std::vector<std::vector<double>> L;
    std::vector<std::vector<double>> U;
    
public:
    Matrix(int size);
    void setCoefficient(int i, int j, double value);
    void setRHS(int i, double value);
    void printSystem();
    void printSolution(const std::vector<double>& x);
    
    bool luDecompose();
    std::vector<double> solveForward();
    std::vector<double> solveBackward(const std::vector<double>& y);
    std::vector<double> solve();
    
    double calculateDeterminant();
};

#endif