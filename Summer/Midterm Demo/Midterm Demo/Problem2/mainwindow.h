#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QString>
#include <sstream>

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
    int findCost(int start, int end);
    int findBreak(int start, int end);
    std::string printStruct(int start, int end, std::string name);
    void compute();
    void paintEvent(QPaintEvent* event) override;
    std::vector<std::pair<int, int>> matrixSize;
    std::vector<std::tuple<int, int, int, int>> cost;
    std::string computeResult;

private:
    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
