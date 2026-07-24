#ifndef DEMO3_H
#define DEMO3_H

#include <QWidget>

namespace Ui {

class Demo3;
}

class Demo3 : public QWidget
{
    Q_OBJECT

public:
    explicit Demo3(QWidget *parent = nullptr);
    ~Demo3();
    static std::vector<std::vector<int> > process;

protected:
    void paintEvent(QPaintEvent *event) override;

private slots:
    void bubble_sort(std::vector<int> &arr, int len, void* widget);
    void run();

private:
    Ui::Demo3 *ui;
    std::vector<int> datas;
    int y = 160;
    void *scrollField;
};

#endif // DEMO3_H
