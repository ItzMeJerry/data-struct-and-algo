#include "demo2.h"
#include "ui_demo2.h"
#include <sstream>
using namespace std;

Demo2::Demo2(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Demo2)
{
    ui->setupUi(this);
    QPushButton *button = findChild<QPushButton*>("Start");
    connect(button, &QPushButton::clicked, this, &Demo2::run);
}

Demo2::~Demo2()
{
    delete ui;
}

void Demo2::print(vector<string> datas){
    QLabel *label = findChild<QLabel*>("Results");
    QString currentText = label->text();
    for (int i = 0; i < datas.size(); i++){
        if (i == 0){
            currentText += datas[i];
        } else {
            currentText += "," + datas[i];
        }
    }
    currentText += '\n';
    label->setText(currentText);
}

int Demo2::getCardNum(string str){
    int type;
    int numb;
    switch(str[0]){
    case 'c':
        type = 0;
        break;
    case 'd':
        type = 13;
        break;
    case 'h':
        type = 26;
        break;
    case 's':
        type = 39;
        break;
    }
    str.erase(str.begin());
    if (str == "A"){
        numb = 12;
    } else if(str == "J"){
        numb = 9;
    } else if(str == "Q"){
        numb = 10;
    } else if(str == "K"){
        numb = 11;
    } else {
        numb = stoi(str);
        //cout << numb << '\n';
    }
    return type + numb;
}

vector<string> Demo2::split(string &str, char seperator){
    vector<string> results;
    istringstream input(str);
    string result;
    while (getline(input, result, seperator)){
        results.push_back(result);
    }
    return results;
}

void Demo2::selection_sort(vector<int> arr, vector<string> &data, int len){
    for (int i = 0; i < len - 1; i++){
        int max = arr[i];
        int maxInd = i;
        for (int j = i; j < len; j++){
            if (arr[j] > max){
                max = arr[j];
                maxInd = j;
            }
        }
        //swap
        int temp = arr[i];
        arr[i] = arr[maxInd];
        arr[maxInd] = temp;
        string dataTemp = data[i];
        data[i] = data[maxInd];
        data[maxInd] = dataTemp;
        print(data);
    }
}

void Demo2::run(){
    QLineEdit *data = findChild<QLineEdit*>("Input");
    string input = data->text().toStdString();
    vector<string> inputs = split(input, ',');
    vector<int> inputNum;
    for (auto singleIn : inputs){
        inputNum.push_back(getCardNum(singleIn));
    }
    selection_sort(inputNum, inputs, inputs.size());
}
