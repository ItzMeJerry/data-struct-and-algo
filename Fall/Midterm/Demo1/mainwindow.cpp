#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    QPushButton *button1 = findChild<QPushButton*>("Demo1");
    connect(button1, &QPushButton::clicked, this, &MainWindow::openDemo1);
    QPushButton *button1_c = findChild<QPushButton*>("Demo1_C");
    connect(button1_c, &QPushButton::clicked, this, &MainWindow::openDemo1_c);
    QPushButton *button2 = findChild<QPushButton*>("Demo2");
    connect(button2, &QPushButton::clicked, this, &MainWindow::openDemo2);
    QPushButton *button2_c = findChild<QPushButton*>("Demo2_C");
    connect(button2_c, &QPushButton::clicked, this, &MainWindow::openDemo2_c);
    QPushButton *button3 = findChild<QPushButton*>("Demo3");
    connect(button3, &QPushButton::clicked, this, &MainWindow::openDemo3);
    QPushButton *button4 = findChild<QPushButton*>("Demo4");
    connect(button4, &QPushButton::clicked, this, &MainWindow::openDemo4);
    QPushButton *button5 = findChild<QPushButton*>("Demo5");
    connect(button5, &QPushButton::clicked, this, &MainWindow::openDemo5);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::openDemo1()
{
    if (!demo1){
        demo1 = new Demo1;
    }
    demo1->show();
}

void MainWindow::openDemo1_c()
{
    if (!demo1_c){
        demo1_c = new Demo1_creative;
    }
    demo1_c->show();
}

void MainWindow::openDemo2()
{
    if (!demo2){
        demo2 = new Demo2;
    }
    demo2->show();
}

void MainWindow::openDemo2_c()
{
    if (!demo2_c){
        demo2_c = new Demo2_creative;
    }
    demo2_c->show();
}

void MainWindow::openDemo3()
{
    if (!demo3){
        demo3 = new Demo3;
    }
    demo3->show();
}

void MainWindow::openDemo4(){
    if (!demo4){
        demo4 = new Demo4;
    }
    demo4->show();
}

void MainWindow::openDemo5(){
    if (!demo5){
        demo5 = new Demo5;
    }
    demo5->show();
}
