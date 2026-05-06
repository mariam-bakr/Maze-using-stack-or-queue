#include "maze.h"
#include <fstream>
#include <sstream>
#include <stack>
#include <queue>
#include <algorithm>

maze::maze() : start{ -1,-1 }, end_{ -1,-1 } {}


void maze::loadFromStrings(const std::vector<std::string>& lines) {
    grid.clear();
    visited.clear();
    path.clear();
    start = { -1,-1 };
    end_ = { -1,-1 };

    int r = (int)lines.size();
    int c = r ? (int)lines[0].size() : 0;
    grid.assign(r, std::vector<int>(c, 0));
    visited.assign(r, std::vector<int>(c, 0));

    for (int i = 0; i < r; ++i) {
        for (int j = 0; j < (int)lines[i].size() && j < c; ++j) {
            char ch = lines[i][j];
            if (ch == '#') grid[i][j] = 1;
            else grid[i][j] = 0;
            if (ch == 'S') start = { i,j };
            if (ch == 'E') end_ = { i,j };
        }
    }
}

bool maze::loadFromFile(const std::string& filename) {
    std::ifstream in(filename);
    if (!in) return false;

    std::vector<std::string> lines;
    std::string line;
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        lines.push_back(line);
    }
    loadFromStrings(lines);
    return true;
}

void maze::setStart(Cell s) { start = s; }
void maze::setEnd(Cell e) { end_ = e; }
maze::Cell maze::getStart() const { return start; }
maze::Cell maze::getEnd() const { return end_; }

void maze::resetVisited() {
    for (auto& row : visited) for (auto& v : row) v = 0;
    path.clear();
}

int maze::rows() const { return (int)grid.size(); }
int maze::cols() const { return rows() ? (int)grid[0].size() : 0; }

bool maze::inBounds(int r, int c) const {
    return r >= 0 && c >= 0 && r < rows() && c < cols();
}


std::vector<maze::Cell> maze::neighbors(Cell cell) const {
    int r = cell.first, c = cell.second;
    std::vector<Cell> out;
    const int dr[4] = { -1, 1, 0, 0 }; 
    const int dc[4] = { 0, 0, -1, 1 };

    for (int k = 0; k < 4; ++k) {
        int nr = r + dr[k], nc = c + dc[k];
        if (inBounds(nr, nc) && grid[nr][nc] == 0 && !visited[nr][nc])
            out.push_back({ nr, nc });
    }
    return out;
}

std::vector<maze::Cell> maze::getPath() const { return path; }


bool maze::solveDFS() {
    resetVisited();
    if (start.first < 0 || end_.first < 0) return false;

    std::stack<Cell> st;
    std::vector<std::vector<Cell>> parent(rows(), std::vector<Cell>(cols(), { -1,-1 }));

    st.push(start);
    visited[start.first][start.second] = 1;
    parent[start.first][start.second] = { -2,-2 };

    bool found = false;
    while (!st.empty()) {
        Cell cur = st.top(); st.pop();
        if (cur == end_) { found = true; break; }

        for (auto nb : neighbors(cur)) {
            visited[nb.first][nb.second] = 1;
            parent[nb.first][nb.second] = cur;
            st.push(nb);
        }
    }

    if (!found) return false;

    
    path.clear();
    for (Cell p = end_; p != Cell{ -2,-2 }; p = parent[p.first][p.second])
        path.push_back(p);
    std::reverse(path.begin(), path.end());
    return true;
}


bool maze::solveBFS() {
    resetVisited();
    if (start.first < 0 || end_.first < 0) return false;

    std::queue<Cell> q;
    std::vector<std::vector<Cell>> parent(rows(), std::vector<Cell>(cols(), { -1,-1 }));

    q.push(start);
    visited[start.first][start.second] = 1;
    parent[start.first][start.second] = { -2,-2 };

    bool found = false;
    while (!q.empty()) {
        Cell cur = q.front(); q.pop();
        if (cur == end_) { found = true; break; }

        for (auto nb : neighbors(cur)) {
            visited[nb.first][nb.second] = 1;
            parent[nb.first][nb.second] = cur;
            q.push(nb);
        }
    }

    if (!found) return false;

    path.clear();
    for (Cell p = end_; p != Cell{ -2,-2 }; p = parent[p.first][p.second])
        path.push_back(p);
    std::reverse(path.begin(), path.end());
    return true;
}


std::string maze::toString() const {
    std::ostringstream oss;
    for (int i = 0; i < rows(); ++i) {
        for (int j = 0; j < cols(); ++j) {
            if (start == Cell{ i,j }) oss << 'S';
            else if (end_ == Cell{ i,j }) oss << 'E';
            else oss << (grid[i][j] ? '#' : ' ');
        }
        if (i < rows() - 1) oss << '\n';
    }
    return oss.str();
}

std::string maze::toStringWithPath() const {
    std::vector<std::vector<char>> out(rows(), std::vector<char>(cols(), ' '));
    for (int i = 0; i < rows(); ++i)
        for (int j = 0; j < cols(); ++j)
            out[i][j] = grid[i][j] ? '#' : ' ';

    for (auto& c : path)
        out[c.first][c.second] = '*';

    out[start.first][start.second] = 'S';
    out[end_.first][end_.second] = 'E';

    std::ostringstream oss;
    for (int i = 0; i < rows(); ++i) {
        for (int j = 0; j < cols(); ++j)
            oss << out[i][j];
        if (i < rows() - 1) oss << '\n';
    }
    return oss.str();
}
