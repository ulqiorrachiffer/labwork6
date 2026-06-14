#include "flip.hpp"
#include <iostream>
#include <vector>

using namespace std;

int main() {
    cout << "МИНИМАЛЬНЫЕ ХОДЫ ДЛЯ ПАТТЕРНА\n";
    
    int n, m;
    cout << "\nВведите размеры доски N x M: ";
    cin >> n >> m;
    
    vector<vector<int>> board(n, vector<int>(m));
    
    cout << "Введите доску (0 - орёл, 1 - решка):\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> board[i][j];
        }
    }
    
    cout << "\nИсходная доска:\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cout << board[i][j] << " ";
        }
        cout << "\n";
    }
    
    FlipGame game(n, m, board);
    game.solve();
    
    return 0;
}