#include <iostream>
#include <cstdio>
#include <cstring>
#include <vector>
#include <sstream>

int answerQuery(int numRows, int numCols, int num0, int num1, int num2, int num3, int num4, int num5);

// 6 presents, 4 rotations for each, 3x3 actual size
char presents[6][4][3][3];

std::string line;
std::vector<std::string> queries;

void printPresent(char present[3][3]) {
    for (int row = 0; row < 3; row++) {
        for (int col = 0; col < 3; col++) {
            std::cout << present[row][col];
        }
        std::cout << std::endl;
    }   
}




int main(int argc, char** argv) {

    // ============================ Input reading ================================

    for (int i = 0; i < 6; i++) {
        std::getline(std::cin, line);
        for (int row = 0; row < 3; row++) {
            std::getline(std::cin, line);
            std::memcpy(presents[i][0][row], line.c_str(), 3 * sizeof(char));
        }
        std::getline(std::cin, line);
    }

    while (std::getline(std::cin, line)) {
        queries.push_back(line);
    }

    // Rotate each present to every possible orientation
    for (int presentNum = 0; presentNum < 6; presentNum++) {
        for (int rotationNum = 1; rotationNum < 4; rotationNum++) {
            presents[presentNum][rotationNum][0][2] = presents[presentNum][rotationNum - 1][0][0];
            presents[presentNum][rotationNum][2][2] = presents[presentNum][rotationNum - 1][0][2];
            presents[presentNum][rotationNum][2][0] = presents[presentNum][rotationNum - 1][2][2];
            presents[presentNum][rotationNum][0][0] = presents[presentNum][rotationNum - 1][2][0];

            presents[presentNum][rotationNum][0][1] = presents[presentNum][rotationNum - 1][1][0];
            presents[presentNum][rotationNum][1][2] = presents[presentNum][rotationNum - 1][0][1];
            presents[presentNum][rotationNum][2][1] = presents[presentNum][rotationNum - 1][1][2];
            presents[presentNum][rotationNum][1][0] = presents[presentNum][rotationNum - 1][2][1];

            presents[presentNum][rotationNum][1][1] = presents[presentNum][rotationNum - 1][1][1];
        }
    }


    for (int i = 0; i < 6; i++) {
        std::cout << "Present " << i << "\n";
        for (int rotationNum = 0; rotationNum < 4; rotationNum++) {
            printPresent(presents[i][rotationNum]);
            std::cout << "\n";
        }
        std::cout << "\n\n\n";
    }

    for (int i = 0; i < queries.size(); i++) {
        std::cout << queries[i] << std::endl;
    }


    // ============================= Solve the queries ========================

    int queriesTrue = 0;

    int numRows, numCols, num0, num1, num2, num3, num4, num5;
    for (int queryNum = 0; queryNum < queries.size(); queryNum++) {
        std::sscanf(queries[queryNum].c_str(), "%dx%d: %d %d %d %d %d %d", &numRows, &numCols, &num0, &num1, &num2, &num3, &num4, &num5);
        // std::cout << numRows << ' ' << numCols << ' ' << num0 << ' ' << num1 << ' ' << num2 << ' ' << num3 << ' ' << num4 << ' ' << num5 << ' ' << std::endl; 
        queriesTrue += answerQuery(numRows, numCols, num0, num1, num2, num3, num4, num5);
        std::cout << "Query " << queryNum << " done.\n";
    }


    std::cout << queriesTrue << std::endl;


    return 0;
}







/*
Checks if there is sufficient room to place the specified present type and rotation
into the coordinates given. Returns true if possible and grid was modified, returns
false if not possible (and grid is left unchanged)
*/
bool checkAndPlace(std::vector<std::vector<char>>& grid, int numRows, int numCols, int curRow, int curCol, int presentNum, int rotationNum) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (presents[presentNum][rotationNum][i][j] == '#' && grid[curRow + i][curCol + j] == '#') {
                return false;
            }
        }
    }

    // Check passed, fill the tiles in
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (presents[presentNum][rotationNum][i][j] == '#') {
                grid[curRow + i][curCol + j] = '#';
            }
        }
    }
    return true;
}


void remove(std::vector<std::vector<char>>& grid, int numRows, int numCols, int curRow, int curCol, int presentNum, int rotationNum) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (presents[presentNum][rotationNum][i][j] == '#') {
                grid[curRow + i][curCol + j] = '.';
            }
        }
    }
}


int backtrack(std::vector<std::vector<char>>& grid, int numRows, int numCols, int curRow, int curCol, int* remaining) {
    // Base case: We placed all tiles, there are none remaining
    bool done = true;
    for (int i = 0; i < 6; i++) {
        if (remaining[i] != 0) {
            done = false;
            break;
        }
    }
    if (done) {
        return 1;
    }

    // (pseudo-)Base case: Our columns indexed out of bounds, make row++ and col = 0
    if (curCol >= numCols - 2) {
        return backtrack(grid, numRows, numCols, curRow + 1, 0, remaining);
    }

    // Base case: Rows went out of bounds: We are done (and have failed)
    if (curRow >= numRows - 2) {
        return 0;
    }

    // Recursive step: Do backtracking

    // Try placing every possible block type and rotation at these coordinates and recurse.
    for (int presentNum = 0; presentNum < 6; presentNum++) {
        for (int rotationNum = 0; rotationNum < 4; rotationNum++) {
            if (presentNum == 5 && rotationNum >= 2) continue; // present 5 only has 2 unique rotations
            // Place present presentNum with rotation rotationNum here
            if (checkAndPlace(grid, numRows, numCols, curRow, curCol, presentNum, rotationNum)) {
                remaining[presentNum] -= 1;
                if (backtrack(grid, numRows, numCols, curRow, curCol + 1, remaining)) return 1; // See if a possible solution exists from here
                remove(grid, numRows, numCols, curRow, curCol, presentNum, rotationNum);
                remaining[presentNum] += 1;
            }
        }
    }
    // The other option is placing nothing here and backtracking, which is also valid
    if (backtrack(grid, numRows, numCols, curRow, curCol + 1, remaining)) return 1;

    // We tried everything and every possibility proved to be infeasible, return false
    return 0;
}





int answerQuery(int numRows, int numCols, int num0, int num1, int num2, int num3, int num4, int num5) {
    // First do trivial fast checks to try and early return

    // If there is more #'s to place than there are tiles, return false
    int gridArea = numRows * numCols;
    if (gridArea < 7 * (num0 + num1 + num2 + num3 + num4 + num5)) { // every present fills 7 cells
        std::cerr << "Early return: false\n";
        return 0;
    }

    // If there is more 3x3 regions in the grid than there are presents to place, return true
    int blocksWide = numRows / 3;
    int blocksTall = numCols / 3;
    int totalRegions = blocksWide * blocksTall;
    if (totalRegions >= num0 + num1 + num2 + num3 + num4 + num5) {
        std::cerr << "Early return: true\n";
        return 1;
    }


    // No trivial solution found, run backtracking algorithm
    std::cerr << "Backtracking..... please wait\n";
    std::vector<std::vector<char>> grid(numRows, std::vector<char>(numCols, '.'));
    int remaining[6] = {num0, num1, num2, num3, num4, num5};
    return backtrack(grid, numRows, numCols, 0, 0, remaining);
}
