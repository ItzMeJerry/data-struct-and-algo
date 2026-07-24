#include "demo4.h"
#include "ui_demo4.h"
#include <sstream>
using namespace std;

Demo4::Demo4(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Demo4)
{
    ui->setupUi(this);
    QPushButton *button = findChild<QPushButton*>("Start");
    connect(button, &QPushButton::clicked, this, &Demo4::run);
}

Demo4::~Demo4()
{
    delete ui;
}

//helper function
int Demo4::getDigit(string number, int digit){ // rightmost digit has index 0
    if (number.length() - 1 < digit){
        return 0;
    }
    return number[number.length() - 1 - digit] - 48;
}

void Demo4::print(){
    string output;
    for (auto nums : process){
        for (int i = 0; i < nums.size(); i++){
            if (i == 0){
                output += nums[i];
            } else {
                output += "," + nums[i];
            }
        }
        output += '\n';
    }
    QLabel *results = findChild<QLabel*>("Results");
    results->setText(QString::fromStdString(output));
}

void Demo4::createVector(vector<int> &vec, int n){
    for (int i = 0; i < n; i++){
        vec.push_back(0);
    }
}

void Demo4::createVector(vector<string> &vec, int n){
    string append;
    for (int i = 0; i < n; i++){
        vec.push_back(append);
    }
}

//sorting algorithm
void Demo4::straight_radix_sort(vector<string> &arr, int maxlen){
    for (int i = 0; i < maxlen; i++){
        vector<int> count;
        vector<string> temp;
        createVector(count, 10);
        createVector(temp, arr.size());
        for (auto num : arr){
            count[getDigit(num, i)]++;
        }
        for (int j = 1; j < count.size(); j++){
            count[j] += count[j - 1];
        }
        for (int j = arr.size() - 1; j >= 0; j--){
            temp[count[getDigit(arr[j], i)] - 1] = arr[j];
            count[getDigit(arr[j], i)]--;
        }
        arr = temp;
        process.push_back(arr);
        print();
    }
}

void Demo4::run(){
    string input;
    QLineEdit *textbox = findChild<QLineEdit*>("Input");
    input = (textbox->text()).toStdString();
    stringstream stream(input);
    vector<int> dataNum;
    int indInput;
    char wasteChar;
    while (true){
        stream >> indInput;
        dataNum.push_back(indInput);
        if (!(stream >> wasteChar)){
            break;
        }
    }
    vector<string> data;
    int maxStringLen = 0;
    for (auto num : dataNum){
        string tempstring = to_string(num);
        if (tempstring.length() > maxStringLen){
            maxStringLen = tempstring.length();
        }
        data.push_back(tempstring);
    }
    straight_radix_sort(data, maxStringLen);
}
