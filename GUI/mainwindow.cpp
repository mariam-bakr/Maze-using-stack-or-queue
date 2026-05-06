#include "mainwindow.h"
#include <QVBoxLayout>
#include <QPushButton>
#include <QFileDialog>

MainWindow::MainWindow(QWidget *parent) : QWidget(parent) {

    view = new MazeWidget;
    view->setMaze(&m);

    QPushButton* loadBtn = new QPushButton("Load Maze");
    QPushButton* dfsBtn  = new QPushButton("Solve DFS");
    QPushButton* bfsBtn  = new QPushButton("Solve BFS");

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->addWidget(view);
    layout->addWidget(loadBtn);
    layout->addWidget(dfsBtn);
    layout->addWidget(bfsBtn);

    connect(loadBtn, &QPushButton::clicked, this, &MainWindow::loadMaze);
    connect(dfsBtn,  &QPushButton::clicked, this, &MainWindow::solveDFS);
    connect(bfsBtn,  &QPushButton::clicked, this, &MainWindow::solveBFS);
}

void MainWindow::loadMaze() {
    QString file = QFileDialog::getOpenFileName(this, "Open Maze File");
    if (!file.isEmpty()) {
        m.loadFromFile(file.toStdString());
        view->update();
    }
}

void MainWindow::solveDFS() {
    m.solveDFS();
    view->update();
}

void MainWindow::solveBFS() {
    m.solveBFS();
    view->update();
}
