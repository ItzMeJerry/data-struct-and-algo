#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QString>
#include <QPoint>
#include <QPainter>
#include <QTimer>
#include <sstream>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

struct tropology{
public:
    int cost;
    int cur;
    int next;
};

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    void compute();
    void singleCalc();
    int findIndex(char c, std::string points);
    std::pair<int, int> getCoord(char c);
    bool inSameSubtree(int a, int b);
    int containsElement(int e);
    void mergeSubtrees(int indexa, int indexb);
    void paintEvent(QPaintEvent* event) override;
    std::vector<std::vector<int>> matrix; //[y][x]
    std::vector<std::tuple<char, char, int>> sides;
    std::vector<char> pointsChar;
    std::vector<std::pair<int, int>> pointCoord;
    std::string points;
    std::vector<tropology> map;
    std::vector<tropology> resultmap;
    std::vector<int> visitmap;
    std::vector<std::vector<int>> subtrees;
    int totalNodes = 0;
    int upperLimit = -1;
    QTimer timer;


private:
    Ui::MainWindow *ui;

private slots:
    void onTimeout();
};
#endif // MAINWINDOW_H
