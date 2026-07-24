#include "mainwindow.h"
#include "./ui_mainwindow.h"
using namespace std;

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    connect(ui->run, &QPushButton::clicked, this, &MainWindow::compute);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::paintEvent(QPaintEvent *event) {

    //QWidget::paintEvent(event);
}



priority_queue<tuple<int, char, char>, vector<tuple<int, char, char>>, cmp> MainWindow::query(char c) {
    priority_queue<tuple<int, char, char>, vector<tuple<int, char, char>>, cmp> res;
    for (auto path : paths){
        if (c == get<1>(path)) res.push(path);
        else if (c == get<2>(path)) res.push({get<0>(path), get<2>(path), get<1>(path)});
    }
    return res;
}

void MainWindow::compute() {
    stringstream startss(ui->start->text().toStdString());
    stringstream pathsss(ui->paths->text().replace(",", " ").toStdString());
    char end1, end2;
    int dist;
    startss >> begin;
    while (!pathsss.eof()){
        pathsss >> end1 >> end2 >> dist;
        paths.push_back({dist, end1, end2});
        allNode.push_back(end1);
        allNode.push_back(end2);
    }
    allNode.erase(unique(allNode.begin(), allNode.end()), allNode.end());
    for (auto node : allNode){
        visited[node];
    }
    visited[begin].dist = 0;
    while (true){
        char smallest = INFINITY;
        int smallestNum = INT_MAX;
        for (auto visiting : visited){
            if (visiting.second.dist < smallestNum && !visiting.second.visited){
                smallestNum = visiting.second.dist;
                smallest = visiting.first;
            }
        }
        if (smallestNum == INT_MAX){
            break;
        }
        priority_queue<tuple<int, char, char>, vector<tuple<int, char, char>>, cmp> foundPath = query(smallest);
        visited[smallest].visited = true;
        while (!foundPath.empty()){
            tuple<int, char, char> currentPath = foundPath.top();
            foundPath.pop();
            if (visited[get<2>(currentPath)].visited){
                continue;
            }
            int newDist = visited[get<1>(currentPath)].dist + get<0>(currentPath);
            if (newDist < visited[get<2>(currentPath)].dist){
                visited[get<2>(currentPath)].dist = newDist;
            }
        }
        visitedHistory.push_back(visited);
        visitHistoryChar.push_back(smallest);
    }
    createTable();
    update();
}

void MainWindow::createTable() {
    QWidget* contentWidget = new QWidget();
    QVBoxLayout* layout = new QVBoxLayout(contentWidget);
    layout->setSpacing(10);
    layout->setContentsMargins(100, 10, 100, 10);

    for (int i = 0; i < visitedHistory.size(); i++){
        auto v = visitedHistory[i];
        QLabel* titleLabel;
        if (begin == visitHistoryChar[i]){
            titleLabel = new QLabel(QString("Initial"));
        } else {
            titleLabel = new QLabel(QString("Including %1").arg(visitHistoryChar[i]));
        }
        layout->addWidget(titleLabel);
        QTableWidget* table = new QTableWidget(2, v.size() + 1);
        TablePointers.push_back(table);
        table->setItem(1, 0, new QTableWidgetItem(QString(begin)));
        int fromIndex = 1;
        for (auto pair : v){
            table->setItem(0, fromIndex, new QTableWidgetItem(QString(pair.first)));
            table->setItem(1, fromIndex, new QTableWidgetItem(QString::fromStdString(to_string(pair.second.dist))));
            fromIndex++;
        }
        table->setFixedSize(500, 100);
        table->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
        layout->addWidget(table, 0, Qt::AlignCenter);
    }

    ui->scrollArea->setWidget(contentWidget);

    ui->scrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    ui->scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    ui->scrollArea->setWidgetResizable(true);
}