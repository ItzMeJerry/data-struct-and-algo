#ifndef DEMO5_H
#define DEMO5_H

#include <QWidget>

namespace Ui {
class Demo5;
}

class Demo5 : public QWidget
{
    Q_OBJECT

public:
    explicit Demo5(QWidget *parent = nullptr);
    ~Demo5();

private slots:
    int mapping(char character);
    void print();
    void quick_sort(int s, int e, std::vector<int> &arr, std::vector<char> &data);
    void run();

private:
    Ui::Demo5 *ui;
    std::vector<std::vector<char>> process;
    std::vector<int> pivotPoint;
};

#endif // DEMO5_H
