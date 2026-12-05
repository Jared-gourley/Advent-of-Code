#include <iostream>
#include <string>

std::string process() {
    std::string megaBarcode = "";

    std::string line;

    while (true) {
        std::getline(std::cin, line);
        if (std::cin.fail()) {
            break;
        }
        megaBarcode += line;
    }

    return megaBarcode;
}

bool isValid(std::string barcode, int instructionCount) {
    // For the amount of instructions we are trying to prove possible, iterate once starting from each initial index
    for (int startIndex = 0; startIndex < instructionCount; startIndex++) {
        char requiredChar = '_';
        for (int iterIndex = startIndex; iterIndex < barcode.size(); iterIndex += instructionCount) {
            if (barcode[iterIndex] != '?') {
                // If it's the first time we saw a real character at this modulo, just assign it and continue
                if (requiredChar == '_') {
                    requiredChar = barcode[iterIndex];
                    continue;
                }

                if (requiredChar != barcode[iterIndex]) {
                    return false;
                }
            }
        }
    }

    return true;
}

int solve(std::string barcode) {
    int instructionCount = 1;
    while (!isValid(barcode, instructionCount)) {
        instructionCount++;
    }

    return instructionCount;
}

// Sooo brute force doesn't work anymore, code a proper solution using modulo stuff
// Try size 1, then 2, then 3, ...

int main() {

    std::string megaBarcode = process();

    long totalInstructions = 0;
    totalInstructions = solve(megaBarcode);

    std::cout << "Total number of instructions needed: " << totalInstructions << std::endl;
    return 0;
}