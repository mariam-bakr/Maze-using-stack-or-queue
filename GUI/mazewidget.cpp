#include "mazewidget.h"
#include <QPainter>

MazeWidget::MazeWidget(QWidget *parent) : QWidget(parent) {
    setMinimumSize(600, 600);
}

void MazeWidget::setMaze(maze *m) {
    m_maze = m;
    update();
}

void MazeWidget::paintEvent(QPaintEvent*) {
    if (!m_maze) return;

    QPainter p(this);

    int rows = m_maze->rows();
    int cols = m_maze->cols();
    int cellSize = 100;

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            QRect rect(c * cellSize, r * cellSize, cellSize, cellSize);
            if (m_maze->toString()[r * (cols + 1) + c] == '#')
                p.fillRect(rect, Qt::black);
            else
                p.fillRect(rect, Qt::white);
            p.drawRect(rect);
        }
    }

    for (auto &cell : m_maze->getPath()) {
        QRect rect(cell.second * cellSize, cell.first * cellSize, cellSize, cellSize);
        p.fillRect(rect, Qt::yellow);
    }

    auto s = m_maze->getStart();
    p.fillRect(QRect(s.second * cellSize, s.first * cellSize, cellSize, cellSize), Qt::green);

    auto e = m_maze->getEnd();
    p.fillRect(QRect(e.second * cellSize, e.first * cellSize, cellSize, cellSize), Qt::red);
}
