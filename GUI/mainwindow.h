#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QWidget>
#include "maze.h"
#include "mazewidget.h"

class MainWindow : public QWidget {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);

private slots:
    void loadMaze();
    void solveDFS();
    void solveBFS();

private:
    maze m;
    MazeWidget* view;
};

#endif
