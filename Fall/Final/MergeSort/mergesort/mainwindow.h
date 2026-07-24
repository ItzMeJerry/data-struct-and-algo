#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPainter>
#include <string>
#include <vector>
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
    void paintEvent(QPaintEvent *event) override;
    std::vector<int> veccpy(std::vector<int> &data, int start, int end);
    void ms(std::vector<int> &data, int start, int end);
    void run();
    std::vector<std::string> split(std::string &str, char seperator);
    ~MainWindow();

private:
    Ui::MainWindow *ui;
    std::vector<std::vector<int>> history;
    std::vector<std::pair<int, int>> pos;
    std::vector<std::pair<std::pair<int, int>, std::pair<int, int>>> factor;
    std::vector<std::string> str;
};
#endif // MAINWINDOW_H
