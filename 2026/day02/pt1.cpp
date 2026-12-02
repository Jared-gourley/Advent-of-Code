#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

std::vector<char> process() {
    char myChar;
    std::vector<char> v;
    while ((myChar = std::getchar()) != EOF && myChar != '\n') {
        v.push_back(myChar);
    }

    return v;
}

std::unordered_map<char, int> encoding = {{'r', 0}, {'o', 1}, {'y', 2},
                                          {'g', 3}, {'b', 4}, {'v', 5}};

int main() {
    long distance = 0;

    std::vector<char> program = process();

    for (char waypoint : program) {
        int curLoc = distance % 6;
        int nextLoc = encoding[waypoint];
        if (curLoc >= nextLoc)
            nextLoc += 6;

        distance += nextLoc - curLoc;
    }

    std::cout << "Distance: " << distance << std::endl;
    return 0;
}