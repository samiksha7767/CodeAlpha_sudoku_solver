#include <iostream>
using namespace std;

int grid[9][9];

// Check whether a number can be placed
bool isSafe(int row, int col, int num)
{
    // Check row and column
    for (int i = 0; i < 9; i++)
    {
        if (grid[row][i] == num ||
            grid[i][col] == num)
            return false;
    }

    // Check 3x3 subgrid
    int startRow = row - row % 3;
    int startCol = col - col % 3;

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (grid[startRow + i][startCol + j] == num)
                return false;
        }
    }

    return true;
}

// Backtracking function
bool solveSudoku()
{
    int row, col;
    bool empty = false;

    // Find an empty cell
    for (row = 0; row < 9; row++)
    {
        for (col = 0; col < 9; col++)
        {
            if (grid[row][col] == 0)
            {
                empty = true;
                break;
            }
        }

        if (empty)
            break;
    }

    // No empty cells means puzzle is solved
    if (!empty)
        return true;

    // Try numbers from 1 to 9
    for (int num = 1; num <= 9; num++)
    {
        if (isSafe(row, col, num))
        {
            grid[row][col] = num;

            if (solveSudoku())
                return true;

            // Backtrack
            grid[row][col] = 0;
        }
    }

    return false;
}

// Display Sudoku grid
void displayGrid()
{
    cout << "\nSolved Sudoku:\n";

    for (int i = 0; i < 9; i++)
    {
        for (int j = 0; j < 9; j++)
        {
            cout << grid[i][j] << " ";
        }
        cout << endl;
    }
}

// Main function
int main()
{
    cout << "Enter Sudoku Grid (Use 0 for empty cells):\n";

    for (int i = 0; i < 9; i++)
    {
        for (int j = 0; j < 9; j++)
        {
            cin >> grid[i][j];
        }
    }

    // Validate input values
    bool valid = true;

    for (int i = 0; i < 9; i++)
    {
        for (int j = 0; j < 9; j++)
        {
            if (grid[i][j] < 0 || grid[i][j] > 9)
                valid = false;

            if (grid[i][j] != 0)
            {
                int num = grid[i][j];
                grid[i][j] = 0;

                if (!isSafe(i, j, num))
                    valid = false;

                grid[i][j] = num;
            }
        }
    }

    if (!valid)
    {
        cout << "Invalid Sudoku Puzzle!";
    }
    else if (solveSudoku())
    {
        displayGrid();
    }
    else
    {
        cout << "No Solution Exists!";
    }

    return 0;
}
