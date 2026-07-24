#ifndef DEMO1_CREATIVE_H
#define DEMO1_CREATIVE_H

#include <QWidget>

namespace Ui {
class Demo1_creative;
}

class Demo1_creative : public QWidget
{
    Q_OBJECT

public:
    explicit Demo1_creative(QWidget *parent = nullptr);
    ~Demo1_creative();

protected:
    void paintEvent(QPaintEvent *event) override;

private slots:
    void run();
    //void print(std::vector< std::vector<std::string> > datas);
    int getCardNum(std::string str);
    std::string getCardFilename(std::string str);
    std::vector<std::string> split(std::string &str, char seperator);
    void insertion_sort(std::vector<int> arr, std::vector<std::string> &data, int max);

private:
    Ui::Demo1_creative *ui;
    std::string results;
    std::vector< std::vector<std::string> > pathnames;
};

#endif // DEMO1_CREATIVE_H
