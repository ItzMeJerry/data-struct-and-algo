#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <demo1.h>
#include <demo1_creative.h>
#include <demo2.h>
#include <demo2_creative.h>
#include <demo3.h>
#include <demo4.h>
#include <demo5.h>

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

private slots:
    void openDemo1();
    void openDemo1_c();
    void openDemo2();
    void openDemo2_c();
    void openDemo3();
    void openDemo4();
    void openDemo5();

private:
    Ui::MainWindow *ui;
    Demo1_creative *demo1_c = 0;
    Demo1 *demo1 = 0;
    Demo2_creative *demo2_c = 0;
    Demo2 *demo2 = 0;
    Demo3 *demo3 = 0;
    Demo4 *demo4 = 0;
    Demo5 *demo5 = 0;
};
#endif // MAINWINDOW_H
