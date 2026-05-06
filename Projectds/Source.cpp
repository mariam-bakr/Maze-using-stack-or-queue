#include <iostream>
#include <vector>
#include "Maze.h"

int main() {
    maze m;

    std::vector<std::string> sample = {
        "##########",
        "#S   #  E#",
        "# ## #   #",
        "#        #",
        "##########"
    };

    m.loadFromStrings(sample);

    std::cout << "Original Maze:\n" << m.toString() << "\n\n";

    std::cout << "Choose solving method:\n1) DFS (stack)\n2) BFS (queue)\nEnter choice: ";
    int choice;
    if (!(std::cin >> choice)) choice = 2;

    bool found = false;
    if (choice == 1) {
        found = m.solveDFS();
        std::cout << "\nDFS Result:\n";
    }
    else {
        found = m.solveBFS();
        std::cout << "\nBFS Result:\n";
    }

    if (found) {
        std::cout << m.toStringWithPath() << "\n\nPath coordinates:\n";
        for (auto& p : m.getPath())
            std::cout << "(" << p.first << "," << p.second << ")\n";
    }
    else {
        std::cout << "No path found.\n";
    }

    return 0;
}
