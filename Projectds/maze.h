#ifndef MAZE_H
#define MAZE_H

#include <vector>
#include <string>
#include <utility>

class maze {
public:
    using Cell = std::pair<int, int>;

    maze();

    void loadFromStrings(const std::vector<std::string>& lines);
    bool loadFromFile(const std::string& filename);

    void setStart(Cell s);
    void setEnd(Cell e);
    Cell getStart() const;
    Cell getEnd() const;

    void resetVisited();

    bool solveDFS();  
    bool solveBFS();  

    std::vector<Cell> getPath() const;
    std::string toString() const;
    std::string toStringWithPath() const;

    int rows() const;
    int cols() const;

private:
    std::vector<std::vector<int>> grid;       
    std::vector<std::vector<int>> visited;    
    std::vector<Cell> path;                   
    Cell start;
    Cell end_;

    bool inBounds(int r, int c) const;
    std::vector<Cell> neighbors(Cell cell) const;
};

#endif // MAZE_H
