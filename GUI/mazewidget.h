#ifndef MAZEWIDGET_H
#define MAZEWIDGET_H

#include <QWidget>
#include "maze.h"

class MazeWidget : public QWidget {
    Q_OBJECT
public:
    explicit MazeWidget(QWidget *parent = nullptr);
    void setMaze(maze* m);

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    maze* m_maze = nullptr;
    int cellSize = 30;
};

#endif
