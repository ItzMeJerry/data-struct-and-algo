#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <iostream>

using namespace std;

#define GAP 30

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    QPushButton *button = findChild<QPushButton*>("Start");
    connect(button, &QPushButton::clicked, this, &MainWindow::run);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::paintEvent(QPaintEvent *event){
    QPainter painter(this);
    int currentX = 30, currentY = 50;
    //painter.drawText(currentX, currentY, QString::fromStdString(to_string(num)));
    for (auto resstr : str){
        painter.drawText(currentX, currentY, QString::fromStdString(resstr));
        currentY+= 30;
    }

}

vector<string> MainWindow::split(string &str, char seperator){
    vector<string> results;
    istringstream input(str);
    string result;
    while (getline(input, result, seperator)){
        results.push_back(result);
    }
    return results;
}

void MainWindow::run(){
    QLineEdit *data = findChild<QLineEdit*>("Input");
    string input = data->text().toStdString();
    vector<string> inputs = split(input, ',');
    vector<int> inputNum;
    for (auto str : inputs){
        inputNum.push_back(stoi(str));
    }
    ms(inputNum, 0, inputNum.size() - 1);
    update();
}

vector<int> MainWindow::veccpy(vector<int> &data, int start, int end){
    return vector<int>(data.begin() + start, data.begin() + end + 1);
}

void MainWindow::ms(vector<int> &data, int start, int end){
    if (end - start < 1){
        return;
    }
    int midpoint = (start + end) / 2;
    history.push_back(data);
    factor.push_back(make_pair(make_pair(start, midpoint), make_pair(midpoint + 1, end)));
    {
        string resStr;
        for (int i = 0; i < data.size(); i++){
            if (i == start){
                resStr += '[';
            }
            if (i == midpoint + 1){
                resStr += '[';
            }
            resStr += to_string(data[i]) + ",";
            if (i == midpoint){
                resStr += ']';
            }
            if (i == end){
                resStr += ']';
            }
        }
        str.push_back(resStr);
        cout << (resStr);
    }
    ms(data, start, midpoint);
    ms(data, midpoint + 1, end);
    vector<int> first = veccpy(data, start, midpoint);
    vector<int> second = veccpy(data, midpoint + 1, end);
    int index = start;
    while (first.size() > 0 && second.size() > 0){
        if (first[0] > second[0]){
            data[index] = second[0];
            second.erase(second.begin());
        } else {
            data[index] = first[0];
            first.erase(first.begin());
        }
        index++;
    }
    while (first.size() > 0){
        data[index] = first[0];
        first.erase(first.begin());
        index++;
    }
    while (second.size() > 0){
        data[index] = second[0];
        second.erase(second.begin());
        index++;
    }
    {
        string resStr;
        for (int i = 0; i < data.size(); i++){
            if (i == start){
                resStr += '[';
            }
            resStr += to_string(data[i]) + ",";
            if (i == end){
                resStr += ']';
            }
        }
        str.push_back(resStr);
        cout << (resStr);
    }
}
