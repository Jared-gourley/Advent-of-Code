
#include <charconv>
#include <cmath>
#include <deque>
#include <iostream>
#include <ranges>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

std::unordered_map<int, std::vector<int>> graph{};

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

    // Do bfs, using the corners as the start points. The furthest away element is the center of the lattice

    std::unordered_set<int> visited{};
    std::deque<std::tuple<int, int>> queue;
    for (const auto &[key, value] : graph) {
        if (value.size() == 2) {
            queue.push_front(std::tuple(key, 0));
            visited.insert(key);
        }
    }

    int maxDistance = 0;
    int maxNode = 0;
    while (!queue.empty()) {
        auto [node, distance] = queue.front();
        queue.pop_front();

        if (distance > maxDistance) {
            maxDistance = distance;
            maxNode = node;
            std::cout << "New max found: " << maxNode << " at distance " << maxDistance << std::endl;
            std::cout << "Current queue size: " << queue.size() << std::endl;
        }

        for (int connection : graph[node]) {
            if (!visited.contains(connection)) {
                queue.push_back(std::tuple(connection, distance + 1));
                // Turns out if you put this at the top of the loop instead of here, the program takes ages and runs OOM
                visited.insert(connection);
            }
        }
    }

    std::cout << "Size of graph: " << graph.size() << std::endl;

    std::cout << "The middle node is " << maxNode << " with a distance of " << maxDistance << std::endl;
    return 0;
}
