#include <deque>
#include <iostream>
#include <set>
#include <string>
#include <vector>

std::vector<std::string> process() {
    std::vector<std::string> barcodes{};

    std::string myString;

    while (true) {
        std::getline(std::cin, myString);
        if (std::cin.fail()) {
            break;
        }
        barcodes.push_back(myString);
    }

    return barcodes;
}

bool isValidSequence(std::string barcode, std::string sequence) {
    int index = 0;
    int seqLen = sequence.length();
    for (char &colour : barcode) {
        if (!(colour == '?' || colour == sequence[index % seqLen])) {
            return false;
        }
        index++;
    }

    // std::cout << "True!!! " << barcode << " " << sequence << std::endl;
    return true;
}

// Given a barcode and dictionary of characters, backtrack to find the smallest length needed to produce this.
// maxLength is a parameter we backtrack over
int dfs(std::string &barcode) {
    // Build dictionary of allowed letters (the ones already found in the string)
    std::set<char> dictionary{};
    for (char instruction : barcode) {
        if (!dictionary.contains(instruction) && instruction != '?') {
            dictionary.insert(instruction);
        }
    }

    // std::cout << barcode << ": ";
    // for (const auto &num : myDict) {
    //     std::cout << num << " ";
    // }
    // std::cout << std::endl;

    if (dictionary.size() == 0 || dictionary.size() == 1)
        return 1;

    // Search all possibilities up to maxLength. If none are valid, increment maxLength and recurse

    // Do not just initialize the deque with empty string, horrible mistake
    std::deque<std::tuple<int, std::string>> curSequences{};
    for (char colour : dictionary) {
        curSequences.push_back(std::tuple(1, std::string{colour}));
    }

    // std::cout << "Please this is the queue ";
    // for (auto [length, sequence] : curSequences) {
    //     std::cout << length << " " << sequence << std::endl;
    // }

    while (true) {
        auto [length, sequence] = curSequences.front();
        curSequences.pop_front();

        int newLength = length + 1;
        for (char colour : dictionary) {
            std::string nextSequence = sequence + colour;
            // std::cout << "trying " << barcode << ", " << nextSequence << std::endl;
            if (isValidSequence(barcode, nextSequence)) {
                return newLength;
            }
            curSequences.push_back(std::tuple(newLength, nextSequence));
        }
    }

    // Unreachable
    return -1;
}

// Brute force with backtracking

int main() {

    std::vector<std::string> barcodes = process();

    long totalInstructions = 0;

    std::cout << "pls " << isValidSequence("bcab", "abc") << std::endl;

    // totalInstructions += dfs(barcodes[0]);
    for (std::string barcode : barcodes) {
        totalInstructions += dfs(barcode);
    }

    std::cout << "Total number of instructions needed: " << totalInstructions << std::endl;
    return 0;
}