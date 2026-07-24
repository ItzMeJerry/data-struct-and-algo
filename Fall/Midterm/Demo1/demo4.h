#ifndef DEMO4_H
#define DEMO4_H

#include <QWidget>

namespace Ui {
class Demo4;
}

class Demo4 : public QWidget
{
    Q_OBJECT

public:
    explicit Demo4(QWidget *parent = nullptr);
    ~Demo4();

private slots:
    int getDigit(std::string number, int digit);

private:
    Ui::Demo4 *ui;
    std::vector<std::vector<std::string>> process;
    void createVector(std::vector<int> &vec, int n);
    void createVector(std::vector<std::string> &vec, int n);
    void print();
    void straight_radix_sort(std::vector<std::string> &arr, int maxlen);
    void run();
};

#endif // DEMO4_H
