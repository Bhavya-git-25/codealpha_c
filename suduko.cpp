#include <iostream>
using namespace std;

int g[9][9];

bool isSafe(int r, int c, int n) {
    for (int i = 0; i < 9; i++)
        if (g[r][i] == n || g[i][c] == n || g[r/3*3 + i/3][c/3*3 + i%3] == n)
            return false;
    return true;
}

// cell goes from 0 to 80
bool solve(int cell) {
    if (cell == 81) return true;
    int r = cell / 9, c = cell % 9;
    if (g[r][c] != 0) return solve(cell + 1);

    for (int n = 1; n <= 9; n++) {
        if (isSafe(r, c, n)) {
            g[r][c] = n;
            if (solve(cell + 1)) return true;
            g[r][c] = 0;            // backtrack
        }
    }
    return false;
}

int main() {
    cout << "Enter 81 numbers with spaces (0 = empty):\n";
    for (int i = 0; i < 81; i++) {
        int r = i / 9, c = i % 9, n;
        if (!(cin >> n) || n < 0 || n > 9 || (n != 0 && !isSafe(r, c, n))) {
            cout << "Invalid puzzle\n";
            return 1;
        }
        g[r][c] = n;
    }
    if (!solve(0)) {
        cout << "No solution\n";
        return 0;
    }
    for (int r = 0; r < 9; r++) {
        for (int c = 0; c < 9; c++)
            cout << g[r][c] << " ";
        cout << "\n";
    }
}