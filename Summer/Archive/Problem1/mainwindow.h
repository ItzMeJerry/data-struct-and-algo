#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPushButton>
#include <QTableWidget>
#include <QVBoxLayout>
#include <iostream>
#include <map>
#include <sstream>
#include <cmath>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

struct visit{
    bool visited = false;
    int dist = INT_MAX;
};

struct cmp{
    bool operator() (std::tuple<int, char, char> a, std::tuple<int, char, char> b){
        if (get<0>(a) < get<0>(b)){
            return true;
        }
        return false;
    }
};

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    std::priority_queue<std::tuple<int, char, char>, std::vector<std::tuple<int, char, char>>, cmp> query(char c);
    void compute();
    void createTable();
    std::map<char, visit> visited;
    std::vector<std::tuple<int, char, char>> paths;
    std::vector<char> allNode;
    std::vector<std::map<char, visit>> visitedHistory;
    std::vector<char> visitHistoryChar;
    std::vector<void*> TablePointers;
    char begin;
    void paintEvent(QPaintEvent *event) override;
private:
    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
