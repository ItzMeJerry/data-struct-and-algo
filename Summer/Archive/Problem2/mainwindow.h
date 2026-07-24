#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTableWidget>
#include <QVBoxLayout>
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
    void compute();
    void showTable();
    std::vector<std::vector<int>> matrix;
    std::vector<std::vector<std::vector<int>>> matrixHistory;
    std::vector<int> temp;
    std::vector<char> charList;
private:
    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
