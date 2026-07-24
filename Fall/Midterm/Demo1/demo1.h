#ifndef DEMO1_H
#define DEMO1_H

#include <QWidget>

namespace Ui {
class Demo1;
}

class Demo1 : public QWidget
{
    Q_OBJECT

public:
    explicit Demo1(QWidget *parent = nullptr);
    ~Demo1();

private slots:
    void run();
    void print(std::vector<std::string> datas);
    int getCardNum(std::string str);
    std::vector<std::string> split(std::string &str, char seperator);
    void insertion_sort(std::vector<int> arr, std::vector<std::string> &data, int max);

private:
    Ui::Demo1 *ui;
    std::string results;
};

#endif // DEMO1_H
