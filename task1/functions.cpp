#include "functions.hpp"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <unistd.h>

using namespace std;

// ЗАДАЧА 1
void task1() {
    const int M = 8, N = 6;
    int matrix[M][N];
    int* products = new int[N];
    
    srand(time(0));
    
    cout << "\n=== ЗАДАЧА 1 ===\n";
    cout << "Матрица 8x6:\n";
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            matrix[i][j] = rand() % 21 - 10;
            cout << matrix[i][j] << "\t";
        }
        cout << endl;
    }
    
    for (int j = 0; j < N; j++) {
        products[j] = 1;
        for (int i = 0; i < M; i++)
            products[j] *= matrix[i][j];
    }
    
    cout << "\nПроизведения:\n";
    int maxIdx = 0, minIdx = 0;
    for (int j = 0; j < N; j++) {
        cout << "Столбец " << j+1 << ": " << products[j] << endl;
        if (products[j] > products[maxIdx]) maxIdx = j;
        if (products[j] < products[minIdx]) minIdx = j;
    }
    
    cout << "\nMax: столбец " << maxIdx+1 << endl;
    cout << "Min: столбец " << minIdx+1 << endl;
    
    delete[] products;
}

// ЗАДАЧА 2 - ЛЕСТНИЦА (пирамида)
void task2() {
    int N;
    cout << "\n=== ЗАДАЧА 2 ===\n";
    cout << "Введите N (максимальное количество чисел в строке): ";
    cin >> N;
    
    if (N < 1 || N > 10) {
        cout << "N от 1 до 10, бро!\n";
        return;
    }
    
    cout << "\nN = " << N << ":\n";
    
    int num = 10;
    for (int i = 1; i <= N; i++) {
        for (int j = 0; j < i; j++) {
            cout << num << " ";
            num += 2;
        }
        cout << endl;
    }
}

// Класс для игры Жизнь
class GameOfLife {
    int h, w;
    bool** grid;
    
    int neighbors(int x, int y) {
        int cnt = 0;
        for (int i = -1; i <= 1; i++)
            for (int j = -1; j <= 1; j++)
                if (i != 0 || j != 0)
                    if (grid[(x+i+h)%h][(y+j+w)%w]) cnt++;
        return cnt;
    }
    
public:
    GameOfLife(int height, int width) : h(height), w(width) {
        grid = new bool*[h];
        for (int i = 0; i < h; i++)
            grid[i] = new bool[w]();
    }
    
    ~GameOfLife() {
        for (int i = 0; i < h; i++) delete[] grid[i];
        delete[] grid;
    }
    
    void clear() {
        for (int i = 0; i < h; i++)
            for (int j = 0; j < w; j++)
                grid[i][j] = false;
    }
    
    void set(int x, int y, bool val) { grid[x][y] = val; }
    
    void random(int dens = 30) {
        for (int i = 0; i < h; i++)
            for (int j = 0; j < w; j++)
                grid[i][j] = (rand() % 100 < dens);
    }
    
    // Blinker (период 2)
    void addBlinker(int x, int y) {
        grid[x][y] = grid[x][y+1] = grid[x][y+2] = true;
    }
    
    // Toad (период 2)
    void addToad(int x, int y) {
        grid[x][y+1] = grid[x][y+2] = grid[x][y+3] = true;
        grid[x+1][y] = grid[x+1][y+1] = grid[x+1][y+2] = true;
    }
    
    // Beacon (период 2)
    void addBeacon(int x, int y) {
        grid[x][y] = grid[x][y+1] = grid[x+1][y] = grid[x+1][y+1] = true;
        grid[x+2][y+2] = grid[x+2][y+3] = grid[x+3][y+2] = grid[x+3][y+3] = true;
    }
    
    // Pulsar (период 3) - упрощённый
    void addPulsar(int x, int y) {
        int pts[][2] = {{2,4},{2,5},{2,6},{2,10},{2,11},{2,12},
                        {4,2},{4,7},{4,9},{4,14},
                        {5,2},{5,7},{5,9},{5,14},
                        {6,2},{6,7},{6,9},{6,14},
                        {7,4},{7,5},{7,6},{7,10},{7,11},{7,12},
                        {9,4},{9,5},{9,6},{9,10},{9,11},{9,12},
                        {10,2},{10,7},{10,9},{10,14},
                        {11,2},{11,7},{11,9},{11,14},
                        {12,2},{12,7},{12,9},{12,14},
                        {14,4},{14,5},{14,6},{14,10},{14,11},{14,12}};
        for (auto& p : pts) grid[x+p[0]][y+p[1]] = true;
    }
    
    // Pentadecathlon (период 15)
    void addPentadecathlon(int x, int y) {
        for (int i = 0; i < 16; i++) {
            grid[x][y+1+i] = true;
            grid[x+2][y+1+i] = true;
        }
        for (int i = 0; i < 5; i++) {
            grid[x+1][y+2+i*2] = true;
            grid[x+1][y+10+i*2] = true;
        }
    }
    
    void update() {
        bool** next = new bool*[h];
        for (int i = 0; i < h; i++) {
            next[i] = new bool[w]();
            for (int j = 0; j < w; j++) {
                int n = neighbors(i, j);
                next[i][j] = grid[i][j] ? (n == 2 || n == 3) : (n == 3);
            }
        }
        for (int i = 0; i < h; i++) {
            for (int j = 0; j < w; j++)
                grid[i][j] = next[i][j];
            delete[] next[i];
        }
        delete[] next;
    }
    
    void show(int gen) {
        system("clear");
        cout << "Поколение " << gen << " | Живых: " << count() << "\n";
        for (int i = 0; i < w+2; i++) cout << "-";
        cout << "\n";
        for (int i = 0; i < h; i++) {
            cout << "|";
            for (int j = 0; j < w; j++)
                cout << (grid[i][j] ? "█" : " ");
            cout << "|\n";
        }
        for (int i = 0; i < w+2; i++) cout << "-";
        cout << "\n";
    }
    
    int count() {
        int c = 0;
        for (int i = 0; i < h; i++)
            for (int j = 0; j < w; j++)
                if (grid[i][j]) c++;
        return c;
    }
    
    void run(int gens, int delay = 200000) {
        for (int g = 0; g < gens; g++) {
            show(g);
            usleep(delay);
            update();
        }
        show(gens);
    }
};

// ЗАДАЧА 3 - СО ВСЕМИ ПЕРИОДИЧЕСКИМИ ФИГУРАМИ
void task3() {
    cout << "\n=== ЗАДАЧА 3 ===\n";
    cout << "1 - Периодические фигуры (blinker, toad, beacon)\n";
    cout << "2 - Сложные фигуры (pulsar, pentadecathlon)\n";
    cout << "3 - Случайная колония\n";
    cout << "Выбор: ";
    
    int choice;
    cin >> choice;
    
    GameOfLife game(30, 40);
    
    if (choice == 1) {
        cout << "\nBlinker (период 2)\n";
        game.addBlinker(15, 18);
        sleep(1);
        game.run(10);
        
        game.clear();
        cout << "\nToad (период 2)\n";
        game.addToad(14, 17);
        sleep(1);
        game.run(10);
        
        game.clear();
        cout << "\nBeacon (период 2)\n";
        game.addBeacon(13, 17);
        sleep(1);
        game.run(10);
    }
    else if (choice == 2) {
        cout << "\nPulsar (период 3)\n";
        game.addPulsar(8, 10);
        sleep(1);
        game.run(20);
        
        game.clear();
        cout << "\nPentadecathlon (период 15)\n";
        game.addPentadecathlon(14, 12);
        sleep(1);
        game.run(30);
    }
    else {
        game.random(25);
        game.run(100);
    }
}