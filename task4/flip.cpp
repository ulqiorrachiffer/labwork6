#include "flip.hpp"
#include <iostream>
#include <queue>
#include <algorithm>
#include <climits>

using namespace std;

FlipGame::FlipGame(int rows, int cols, const vector<vector<int>>& initial) 
    : n(rows), m(cols), board(initial) {}

int FlipGame::countDifferences(const vector<vector<int>>& target) {
    int diff = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (board[i][j] != target[i][j]) {
                diff++;
            }
        }
    }
    return diff;
}

int FlipGame::countMoves(const vector<vector<int>>& target) {
    // Создаём копию доски для симуляции
    vector<vector<int>> temp = board;
    int moves = 0;
    
    // Жадный алгоритм: идём слева направо, сверху вниз
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (temp[i][j] != target[i][j]) {
                // Нужно перевернуть
                moves++;
                temp[i][j] ^= 1; // переворачиваем текущую
                
                // Переворачиваем соседа (правого или нижнего)
                if (j + 1 < m) {
                    temp[i][j + 1] ^= 1;
                } else if (i + 1 < n) {
                    temp[i + 1][j] ^= 1;
                } else {
                    // Если нет соседей - невозможно
                    return INT_MAX;
                }
            }
        }
    }
    
    // Проверяем, совпадает ли с целевым паттерном
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (temp[i][j] != target[i][j]) {
                return INT_MAX;
            }
        }
    }
    
    return moves;
}

int FlipGame::solve() {
    // Генерируем два шахматных паттерна
    vector<vector<int>> pattern1(n, vector<int>(m));
    vector<vector<int>> pattern2(n, vector<int>(m));
    
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if ((i + j) % 2 == 0) {
                pattern1[i][j] = 0;
                pattern2[i][j] = 1;
            } else {
                pattern1[i][j] = 1;
                pattern2[i][j] = 0;
            }
        }
    }
    
    cout << "\nПаттерн 1 (0 на чётных):\n";
    printBoard(pattern1);
    cout << "Паттерн 2 (1 на чётных):\n";
    printBoard(pattern2);
    
    // Считаем минимальное количество ходов
    int moves1 = countMoves(pattern1);
    int moves2 = countMoves(pattern2);
    
    cout << "\nХодов для паттерна 1: " << (moves1 == INT_MAX ? -1 : moves1) << "\n";
    cout << "Ходов для паттерна 2: " << (moves2 == INT_MAX ? -1 : moves2) << "\n";
    
    int result = min(moves1, moves2);
    
    if (result == INT_MAX) {
        cout << "\nНевозможно достичь ни одного паттерна!\n";
        return -1;
    }
    
    cout << "\nМинимальное количество ходов: " << result << "\n";
    return result;
}

void FlipGame::printBoard(const vector<vector<int>>& b) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cout << b[i][j] << " ";
        }
        cout << "\n";
    }
    cout << "\n";
}