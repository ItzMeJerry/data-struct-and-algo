#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPainter>
#include <vector>
#include <sstream>
#include <cmath>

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
    int findIndex(char c, std::string points);
    void compute();
    std::pair<int, int> getCoord(char c);
    void paintEvent(QPaintEvent* event) override;
    std::vector<std::vector<int>> matrix; //[y][x]
    std::vector<std::tuple<char, char, int>> sides;
    std::vector<char> pointsChar;
    std::vector<std::pair<int, int>> pointCoord;
    std::string points;
private:
    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
