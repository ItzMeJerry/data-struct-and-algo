#include "demo2_creative.h"
#include "ui_demo2_creative.h"
#include <sstream>
#include <QPainter>
#include <QLineEdit>
using namespace std;

Demo2_creative::Demo2_creative(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Demo2_creative)
{
    ui->setupUi(this);
    QPushButton *button = findChild<QPushButton*>("Start");
    connect(button, &QPushButton::clicked, this, &Demo2_creative::run);
}

Demo2_creative::~Demo2_creative()
{
    delete ui;
}

void Demo2_creative::paintEvent(QPaintEvent *event){
    QPainter painter(this);
    int x = 0;
    int y = 40;
    for (auto row : pathnames){
        for (auto col : row){
            QImage img(QString::fromStdString("/Users/jerrylan/Desktop/Current Semester/Algorithms/Demo1/assets/" + col + ".png"));
            img = img.scaledToHeight(146);
            img = img.scaledToWidth(100);
            painter.drawImage(x, y, img);
            x += 100;
        }
        x = 0;
        y += 146;
    }
}

int Demo2_creative::getCardNum(string str){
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

string Demo2_creative::getCardFilename(string str){
    string type;
    string numb;
    char firstChar = str[0];
    str.erase(str.begin());
    if (str == "A"){
        numb = "ace";
    } else if(str == "J"){
        numb = "jack";
    } else if(str == "Q"){
        numb = "queen";
    } else if(str == "K"){
        numb = "king";
    } else {
        numb = str;
        //cout << numb << '\n';
    }
    switch(firstChar){
    case 'c':
        type = "clubs";
        break;
    case 'd':
        type = "diamonds";
        break;
    case 'h':
        type = "hearts";
        break;
    case 's':
        type = "spades";
        break;
    }
    return numb + "_of_" + type;
}

vector<string> Demo2_creative::split(string &str, char seperator){
    vector<string> results;
    istringstream input(str);
    string result;
    while (getline(input, result, seperator)){
        results.push_back(result);
    }
    return results;
}

void Demo2_creative::selection_sort(vector<int> arr, vector<string> &data, int len){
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
        pathnames.push_back(data);
        update();
    }
}

void Demo2_creative::run(){
    QLineEdit *data = findChild<QLineEdit*>("Input");
    string input = data->text().toStdString();
    vector<string> inputs = split(input, ',');
    vector<int> inputNum;
    vector<string> cardFilename;
    for (auto singleIn : inputs){
        inputNum.push_back(getCardNum(singleIn));
        cardFilename.push_back(getCardFilename(singleIn));
    }
    selection_sort(inputNum, cardFilename, inputs.size());
}
