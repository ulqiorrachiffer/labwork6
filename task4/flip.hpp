#ifndef FLIP_HPP
#define FLIP_HPP

#include <vector>
#include <string>

using namespace std;

class FlipGame {
private:
    int n, m;
    vector<vector<int>> board;
    
    int countMoves(const vector<vector<int>>& target);
    int countDifferences(const vector<vector<int>>& target);
    
public:
    FlipGame(int rows, int cols, const vector<vector<int>>& initial);
    int solve();
    void printBoard(const vector<vector<int>>& b);
};

#endif