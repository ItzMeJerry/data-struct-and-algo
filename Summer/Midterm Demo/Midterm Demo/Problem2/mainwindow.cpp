#include "mainwindow.h"
#include "ui_mainwindow.h"
using namespace std;

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    connect(ui->calculate, &QPushButton::clicked, this, &MainWindow::compute);

}

MainWindow::~MainWindow()
{
    delete ui;
}

int MainWindow::findCost(int start, int end){
    if (start == end){
        return 0;
    }
    for (auto singleCost : cost){
        if (get<0>(singleCost) == start && get<1>(singleCost) == end){
            return get<2>(singleCost);
        }
    }
}

int MainWindow::findBreak(int start, int end){
    if (start == end){
        return 0;
    }
    for (auto singleCost : cost){
        if (get<0>(singleCost) == start && get<1>(singleCost) == end){
            return get<3>(singleCost);
        }
    }
}

string MainWindow::printStruct(int start, int end, string name){
    if (end - start == 1){
        return '(' + string(1, name[start - 1]) + string(1, name[end - 1]) + ')';
    }
    if (start == end){
        return string(1, name[start - 1]);
    }
    int k = findBreak(start, end);
    int sec1start = start, sec1end = k, sec2start = k + 1, sec2end = end;
    return '(' + printStruct(sec1start, sec1end, name) + printStruct(sec2start, sec2end, name) + ')';
}

void MainWindow::compute(){
    string input = ui->size->text().toStdString();
    stringstream ss(input);
    string token;
    vector<std::string> result;

    while (getline(ss, token, ',')) {
        result.push_back(token);
    }

    for (auto singleResult : result){
        char first, second, waste;
        stringstream temp(singleResult);
        temp >> first >> waste >> second;
        matrixSize.push_back(make_pair(first - '0', second - '0'));
    }

    int matrixAmt = result.size();
    int calcRounds = matrixAmt - 1;

    //matrixSize = {make_pair(4, 2), make_pair(2, 3), make_pair(3, 1), make_pair(1, 2), make_pair(2, 2), make_pair(2, 3)};
    string name = ui->Name->text().toStdString();

    for (int i = 2; i <= matrixAmt; i++){ // how many matrix we are dealing rn
        int start = 1, end = i;
        for (int j = 0; j < calcRounds; j++){
            int lowestCost;
            int breakfrom;
            for (int k = start; k < end; k++){
                int sec1start = start, sec1end = k, sec2start = k + 1, sec2end = end;
                int tempcost = findCost(sec1start, sec1end) + findCost(sec2start, sec2end) + (matrixSize[start - 1].first * matrixSize[end - 1].second * matrixSize[sec1end - 1].second);
                if (k == start){
                    lowestCost = tempcost;
                    breakfrom = sec1end;
                } else {
                    if (tempcost < lowestCost){
                        lowestCost = tempcost;
                        breakfrom = sec1end;
                    }
                }
            }
            cost.push_back(make_tuple(start, end, lowestCost, breakfrom));
            start++, end++;
        }
        calcRounds--;
    }
    stringstream temp;
    temp << printStruct(1, matrixAmt, name) << ' ' << findCost(1, matrixAmt);
    computeResult = temp.str();
}

void MainWindow::paintEvent(QPaintEvent* event){
    ui->output->setText(QString::fromStdString(computeResult));
};
