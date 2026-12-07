#include <algorithm>
#include <charconv>
#include <cmath>
#include <deque>
#include <format>
#include <iostream>
#include <ranges>
#include <string>
#include <unordered_map>
#include <vector>

std::unordered_map<int, std::vector<int>> graph{};
std::array<std::array<int, 2000>, 2000> lights{};

// Let me print vectors ffs
template <typename T> std::ostream &operator<<(std::ostream &os, const std::vector<T> &vec) {
    os << "[";
    for (size_t i = 0; i < vec.size(); ++i) {
        os << vec[i];
        if (i + 1 < vec.size()) {
            os << ", ";
        }
    }
    os << "]";
    return os;
}

void process() {

    std::string line;

    while (true) {
        std::getline(std::cin, line);
        if (std::cin.fail()) {
            break;
        }
        std::string_view lineView = line;

        int split = lineView.find('-');
        std::string_view numStr = lineView.substr(0, split);
        int node1 = 0;
        std::from_chars(numStr.data(), numStr.data() + numStr.size(), node1);

        if (!graph.contains(node1)) {
            graph[node1] = std::vector<int>{};
        }

        std::string_view links = lineView.substr(split + 1);

        for (const auto word : std::views::split(links, ',')) {
            auto node2Str = std::string_view(word.begin(), word.end());
            int node2 = 0;
            std::from_chars(node2Str.data(), node2Str.data() + node2Str.size(), node2);

            // node1 is the head node, node2 is the node pointed at. Connect the adjacency list both ways
            if (!graph.contains(node2)) {
                graph[node2] = std::vector<int>{};
            }

            graph[node1].push_back(node2);
            graph[node2].push_back(node1);
        }
    }

    return;
}

int main() {

    process();

    int arrayLen = std::sqrt(graph.size());

    std::unordered_map<int, std::tuple<int, int>> visited{};

    // ================ Build the edges of the lights. Let the first corner found be (0, 0) ================

    int node = 0;
    for (const auto &[key, value] : graph) {
        if (value.size() == 2) {
            node = key;
            break;
        }
    }

    // Top row
    int index = 0;
    do {
        lights[0][index] = node;
        visited[node] = std::tuple(0, index);
        for (int connection : graph[node]) {
            if (graph[connection].size() < 4 && !visited.contains(connection)) {
                node = connection;
                break;
            }
        }
        index++;
    } while (graph[node].size() > 2);

    // Right column
    index = 0;
    do {
        lights[index][arrayLen - 1] = node;
        visited[node] = std::tuple(index, arrayLen - 1);
        for (int connection : graph[node]) {
            if (graph[connection].size() < 4 && !visited.contains(connection)) {
                node = connection;
                break;
            }
        }
        index++;
    } while (graph[node].size() > 2);

    // Bottom row
    do {
        lights[arrayLen - 1][index] = node;
        visited[node] = std::tuple(arrayLen - 1, index);
        for (int connection : graph[node]) {
            if (graph[connection].size() < 4 && !visited.contains(connection)) {
                node = connection;
                break;
            }
        }
        index--;
    } while (graph[node].size() > 2);
    
    // Left column
    index = arrayLen - 1;
    do {
        lights[index][0] = node;
        visited[node] = std::tuple(index, 0);
        for (int connection : graph[node]) {
            if (graph[connection].size() < 4 && !visited.contains(connection)) {
                node = connection;
                break;
            }
        }
        index--;
    } while (index > 0); // Final corner is already visited so this loop wouldn't end properly

    int node11; // Find the ID of node (1, 1)
    for (int node : graph[lights[0][1]]) {
        auto &connections = graph[lights[1][0]];
        if (std::find(connections.begin(), connections.end(), node) != connections.end()) {
            node11 = node;
            break;
        }
    }

    // =====================================================================================================

    // Start at (1,1) and bfs while keeping track of the coordinates. 
    // Every reached node will have at least two visited neighbours which will make it clear what its coordinates are.
    std::deque<int> queue;
    queue.push_back(node11);
    while (!queue.empty()) {
        int node = queue.front();
        queue.pop_front();
        if (visited.contains(node)) { // Make sure you early return to not make the queue grow way too large
            continue;
        }

        int minRow = 10000000;
        int minCol = 10000000;
        for (int connection : graph[node]) {
            if (visited.contains(connection)) {
                auto [newRow, newCol] = visited[connection];
                minRow = std::min(minRow, newRow);
                minCol = std::min(minCol, newCol);
            }
            else {
                queue.push_back(connection);
            }
        }

        visited[node] = std::tuple(minRow + 1, minCol + 1);
        lights[minRow + 1][minCol + 1] = node;
    }


    /*
    Print the entire graph and analyze it. Just by looking at the relationship between 1, 2, and 3, it seems like we
    need to rotate 90 degrees clockwise and then flip vertically. The scale seems to be 1, since 1 and 3's coordinates
    in the array and 9 and 5 apart, just like the advent of code example describes. Simply count to find the coordinates
    of 2026.

    */

    for (int i = 0; i < arrayLen + 2; i++) {
        for (int j = 0; j < arrayLen + 1; j++) {
            std::cout << std::format("{:4} ", lights[i][j]);
        }
        std::cout << std::endl;
    }
    std::cout << std::endl;

    std::cout << "Size of graph: " << graph.size() << std::endl;

    return 0;
}
