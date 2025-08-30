#include <iostream>
#include <vector>

using namespace std;

// Sudoku grid size
const int GRID_SIZE = 9;

// Function to check if a number is valid in the given position
bool isValid(const vector<vector<int>>& grid, int row, int col, int num) {
    // Check row
    for (int i = 0; i < GRID_SIZE; i++) {
        if (grid[row][i] == num) {
            return false;
        }
    }

    // Check column
    for (int i = 0; i < GRID_SIZE; i++) {
        if (grid[i][col] == num) {
            return false;
        }
    }

    // Check 3x3 subgrid
    int subGridRow = (row / 3) * 3;
    int subGridCol = (col / 3) * 3;
    for (int i = subGridRow; i < subGridRow + 3; i++) {
        for (int j = subGridCol; j < subGridCol + 3; j++) {
            if (grid[i][j] == num) {
                return false;
            }
        }
    }

    return true;
}

// Recursive function to solve the Sudoku puzzle
bool solveSudoku(vector<vector<int>>& grid) {
    for (int row = 0; row < GRID_SIZE; row++) {
        for (int col = 0; col < GRID_SIZE; col++) {
            if (grid[row][col] == 0) {
                for (int num = 1; num <= GRID_SIZE; num++) {
                    if (isValid(grid, row, col, num)) {
                        grid[row][col] = num;
                        if (solveSudoku(grid)) {
                            return true;
                        }
                        grid[row][col] = 0;
                    }
                }
                return false;
            }
        }
    }
    return true;
}

int main() {
    // Example Sudoku grid
    vector<vector<int>> grid = {
        {0, 0, 0, 2, 6, 0, 7, 0, 1},
        {6, 8, 0, 0, 7, 0, 0, 9, 0},
        {1, 9, 0, 0, 0, 4, 5, 0, 0},
        {8, 2, 0, 1, 0, 0, 0, 4, 0},
        {0, 0, 4, 6, 0, 2, 9, 0, 0},
        {0, 5, 0, 0, 0, 3, 0, 2, 8},
        {0, 0, 9, 3, 0, 0, 0, 7, 4},
        {0, 4, 0, 0, 5, 0, 0, 3, 6},
        {7, 0, 3, 0, 1, 8, 0, 0, 0}
    };

    if (solveSudoku(grid)) {
        cout << "Sudoku puzzle solved:" << endl;
        for (const auto& row : grid) {
            for (int num : row) {
                cout << num << " ";
            }
            cout << endl;
        }
    } else {
        cout << "Unable to solve the Sudoku puzzle." << endl;
    }

    return 0;
}