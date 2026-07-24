#include "demo1.h"
#include "ui_demo1.h"
#include <sstream>
using namespace std;

Demo1::Demo1(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Demo1)
{
    ui->setupUi(this);
    QPushButton *button = findChild<QPushButton*>("Start");
    connect(button, &QPushButton::clicked, this, &Demo1::run);
}

Demo1::~Demo1()
{
    delete ui;
}

void Demo1::print(vector<string> datas){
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

int Demo1::getCardNum(string str){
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

vector<string> Demo1::split(string &str, char seperator){
    vector<string> results;
    istringstream input(str);
    string result;
    while (getline(input, result, seperator)){
        results.push_back(result);
    }
    return results;
}

void Demo1::insertion_sort(vector<int> arr, vector<string> &data, int max){
    for (int i = 1; i < max; i++){
        int val = arr[i];
        string dataVal = data[i];
        int j = i;
        while (arr[j - 1] < val && j >= 1){
            arr[j] = arr[j - 1];
            data[j] = data[j - 1];
            j--;
        }
        arr[j] = val;
        data[j] = dataVal;
        print(data);
    }
}

void Demo1::run(){
    QLineEdit *data = findChild<QLineEdit*>("Input");
    string input = data->text().toStdString();
    vector<string> inputs = split(input, ',');
    vector<int> inputNum;
    for (auto singleIn : inputs){
        inputNum.push_back(getCardNum(singleIn));
    }
    insertion_sort(inputNum, inputs, inputs.size());
}
