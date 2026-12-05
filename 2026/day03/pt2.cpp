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

// Find all trees to the right and below this tree.
// Do not do directly below though, as that is caught by more leftward trees
std::vector<std::tuple<int, int>> findRightAndBelowTrees(std::vector<std::string> &grid, int row, int col, int numRows,
                                                         int numCols) {
    std::vector<std::tuple<int, int>> trees{};
    int newCol = col + 1;
    while (row < numRows) {
        while (newCol < numCols) {
            if (grid[row][newCol] == '#') {
                trees.push_back(std::tuple(row, newCol));
            }
            newCol++;
        }
        row++;
        newCol = col + 1;
    }
    // for (auto &[myRow, myCol] : trees) {
    //     std::cout << myRow << " " << myCol << " ";
    // }
    // std::cout << std::endl;

    return trees;
}

bool isSquare(std::vector<std::string> &grid, int row, int col, int newRow, int newCol, int numRows, int numCols) {
    // std::cout << "Is it square?" << std::endl;
    // std::cout << "Init " << row << " " << col << " " << newRow << " " << newCol << " " << numRows << " " << numCols
    //           << std::endl;

    int verticalOffset = newRow - row;
    int dist = (newCol - col) + verticalOffset;

    int bottomLeftCol = (col) - verticalOffset;
    int bottomLeftRow = (row + dist) - verticalOffset;

    int bottomRightCol = (newCol) - verticalOffset;
    int bottomRightRow = (row + dist);

    // std::cout << "Squaring " << verticalOffset << " " << bottomLeftRow << " " << bottomLeftCol << " "
    //           << bottomRightRow << " " << bottomRightCol << std::endl;

    if (bottomLeftCol >= numCols || bottomLeftCol < 0)
        return false;
    if (bottomRightCol >= numCols || bottomRightCol < 0)
        return false;
    if (bottomLeftRow >= numRows || bottomLeftRow < 0)
        return false;
    if (bottomRightRow >= numRows || bottomRightRow < 0)
        return false;

    // std::cout << "Maybe?\n" << std::endl;

    return grid[bottomLeftRow][bottomLeftCol] == '#' && grid[bottomRightRow][bottomRightCol] == '#';
}

int main() {

    std::vector<std::string> grid = process();

    int numRows = grid.size();
    int numCols = grid[0].size();

    // std::cout << numRows << " " << numCols << std::endl;

    // for (std::string myString : grid) {
    //     std::cout << myString << std::endl;
    // }

    // Loop until we hit a # and then find all #'s that are right and below it
    // (but not directly below, that would overcount)
    int numSquares = 0;
    for (int row = 0; row < numRows; row++) {
        for (int col = 0; col < numCols; col++) {
            if (grid[row][col] == '#') {
                std::vector<std::tuple<int, int>> trees = findRightAndBelowTrees(grid, row, col, numRows, numCols);
                if (trees.empty())
                    break;

                for (auto &[nextRow, nextCol] : trees) {
                    if (nextRow >= numRows) {
                        break;
                    }

                    // std::cout << "Testing " << row << " " << col << " " << nextRow << " " << nextCol << std::endl;

                    if (isSquare(grid, row, col, nextRow, nextCol, numRows, numCols)) {
                        numSquares++;
                    }

                }
            }
        }
    }

    std::cout << "Number of squares: " << numSquares << std::endl;
    return 0;
}