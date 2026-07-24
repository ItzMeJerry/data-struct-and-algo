#ifndef DEMO2_CREATIVE_H
#define DEMO2_CREATIVE_H

#include <QWidget>

namespace Ui {
class Demo2_creative;
}

class Demo2_creative : public QWidget
{
    Q_OBJECT

public:
    explicit Demo2_creative(QWidget *parent = nullptr);
    ~Demo2_creative();

protected:
    void paintEvent(QPaintEvent *event) override;

private slots:
    void run();
    //void print(std::vector< std::vector<std::string> > datas);
    int getCardNum(std::string str);
    std::string getCardFilename(std::string str);
    std::vector<std::string> split(std::string &str, char seperator);
    void selection_sort(std::vector<int> arr, std::vector<std::string> &data, int len);

private:
    Ui::Demo2_creative *ui;
    std::string results;
    std::vector< std::vector<std::string> > pathnames;
};

#endif // DEMO2_CREATIVE_H
