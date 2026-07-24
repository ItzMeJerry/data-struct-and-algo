#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QString>
#include <vector>
#include <tuple>
#include <map>
#include <sstream>
#include <iostream>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class List{
public:
    std::vector<std::tuple<char, int, int>> list; // <item, price, cal>
    void remove(std::vector<char> keep);
};

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    std::string ueslessstring(std::map<char, int> e);
    List initList();
    void paintEvent(QPaintEvent* event) override;
    void computation();
    std::string screenOutput;

private:
    Ui::MainWindow *ui;
};

#endif // MAINWINDOW_H
