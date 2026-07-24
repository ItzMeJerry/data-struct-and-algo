#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTime>
#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <QPainter>
#include <thread>
#include <chrono>

typedef struct node{
    node *left = nullptr, *right = nullptr;
    node *mum = nullptr;
    int val;
    int height = -1;
} node;

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    void run();
    std::vector<std::string> split(std::string &str, char seperator);
    node* insert(node* head, int insval);
    void paintEvent(QPaintEvent *event) override;
    void drawTreeRecur(node* target, std::pair<int, int> currentCoord, int baseline, int height);
    int calWidth(int num, int height);
    int resolveHeight(node* target);
    int balFactor(node* target);
    void delay(int milisec);
    node* calHeight(node* ass);
    node* insToTree(node* head, int insval);
    node *head = nullptr;

private:
    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
