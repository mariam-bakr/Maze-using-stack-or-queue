#ifndef MAZE_H
#define MAZE_H

#include <vector>
#include <string>
#include <utility>

class maze {
public:
    using Cell = std::pair<int, int>;

    maze();

    // Loading
    void loadFromStrings(const std::vector<std::string>& lines);
    bool loadFromFile(const std::string& filename);

    // Start / End
    void setStart(Cell s);
    void setEnd(Cell e);
    Cell getStart() const;
    Cell getEnd() const;

    // Solving
    bool solveDFS();
    bool solveBFS();

    // Info
    int rows() const;
    int cols() const;

    // Output
    std::vector<Cell> getPath() const;
    std::string toString() const;
    std::string toStringWithPath() const;

private:
    // Helpers
    bool inBounds(int r, int c) const;
    std::vector<Cell> neighbors(Cell cell) const;
    void resetVisited();

    // Data
    std::vector<std::vector<int>> grid;     // 0 = empty, 1 = wall
    std::vector<std::vector<int>> visited;
    std::vector<Cell> path;

    Cell start;
    Cell end_;
};

#endif // MAZE_H
