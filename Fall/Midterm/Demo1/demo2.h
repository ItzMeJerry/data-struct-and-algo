#ifndef DEMO2_H
#define DEMO2_H

#include <QWidget>

namespace Ui {
class Demo2;
}

class Demo2 : public QWidget
{
    Q_OBJECT

public:
    explicit Demo2(QWidget *parent = nullptr);
    ~Demo2();

private slots:
    void run();
    void print(std::vector<std::string> datas);
    int getCardNum(std::string str);
    std::vector<std::string> split(std::string &str, char seperator);
    void selection_sort(std::vector<int> arr, std::vector<std::string> &data, int max);

private:
    Ui::Demo2 *ui;
    std::string results;
};

#endif // DEMO2_H
