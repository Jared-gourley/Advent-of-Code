#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

std::unordered_map<char, int> process() {
    std::unordered_map<char, int> freqs = {{'r', 0}, {'o', 0}, {'y', 0},
                                           {'g', 0}, {'b', 0}, {'v', 0}};

    char myChar;
    std::vector<char> v;
    while ((myChar = std::getchar()) != EOF && myChar != '\n') {
        freqs[myChar]++;
    }

    return freqs;
}

int main() {
    // This change actually simplifies the problem, we can just be greedy and
    // spam every colour in batches

    std::unordered_map<char, int> freqs = process();

    long distance = 0;

    distance += freqs['r'] * 6; // Handle r immediately rather than in the loop
    int gap = 5; // Distance from current waypoint to next waypoint when
                 // changing colours. We choose optimally to keep it at 5 but it
                 // could go down if we are missing a colour entirely

    for (char colour : "vbgyo") {
        if (freqs[colour] > 0) {
            distance += gap + (freqs[colour] - 1) * 6;
            gap = 5;
        }
        else {
          gap -= 1;
        }
    }

    std::cout << "Distance: " << distance << std::endl;
    return 0;
}