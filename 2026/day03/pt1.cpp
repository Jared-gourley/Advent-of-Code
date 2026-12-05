#include <iostream>
#include <string>
#include <vector>

std::vector<std::string> process() {
    std::vector<std::string> grid{};

    std::string myString;

    while (true) {
        std::getline(std::cin, myString);
        if (std::cin.fail()) {
            break;
        }
        grid.push_back(myString);
    }

    return grid;
}

std::vector<int> findRightTrees(std::vector<std::string> &grid, int row, int col, int numRows, int numCols) {

    std::vector<int> trees{};
    col++;
    while (col < numCols) {
        if (grid[row][col] == '#') {
            trees.push_back(col);
        }
        col++;
    }
    // for (int nextCol : trees) {
    //     std::cout << nextCol << " ";
    // }
    // std::cout << std::endl;

    return trees;
}

int main() {

    std::vector<std::string> grid = process();

    int numRows = grid.size();
    int numCols = grid[0].size();

    // std::cout << numRows << " " << numCols << std::endl;

    // for (std::string myString : grid) {
    //     std::cout << myString << std::endl;
    // }

    // Loop until we hit a # and then find the next # to its right
    // Then check the bottom two corresponding cells to see if that's a square
    int numSquares = 0;
    for (int row = 0; row < numRows; row++) {
        for (int col = 0; col < numCols; col++) {
            if (grid[row][col] == '#') {
                std::vector<int> nextCols = findRightTrees(grid, row, col, numRows, numCols);
                if (nextCols.empty())
                    break;

                for (int nextCol : nextCols) {
                    int dist = nextCol - col;
                    int nextRow = row + dist;
                    if (nextRow >= numRows) {
                        break;
                    }

                    // std::cout << "Testing " << row << " " << col << " " << nextRow << " " << nextCol << std::endl;

                    if (grid[nextRow][col] == '#' && grid[nextRow][nextCol] == '#') {
                        numSquares++;
                    }
                    
                }
                col = nextCols[0] - 1;
            }
        }
    }

    std::cout << "Number of squares: " << numSquares << std::endl;
    return 0;
}