#include "demo5.h"
#include "ui_demo5.h"
#include <sstream>
using namespace std;

Demo5::Demo5(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Demo5)
{
    ui->setupUi(this);
    QPushButton *button = findChild<QPushButton*>("Start");
    connect(button, &QPushButton::clicked, this, &Demo5::run);
}

Demo5::~Demo5()
{
    delete ui;
}

int Demo5::mapping(char character){
    //upper case
    if (character >= 65 && character <= 90){
        return character + 32;
    }
    //lower case
    return character - 32;
}

void Demo5::print(){
    QString result;
    for (int i = 0; i < process.size(); i++){
        for (int j = 0; j < process[i].size(); j++){
            if (pivotPoint[i] == j && j == 0){
                result += "<font color='red'>";
                result += process[i][j];
                result += "</font>";
            } else if(pivotPoint[i] == j){
                result += ",<font color='red'>";
                result += process[i][j];
                result += "</font>";
            } else if(j == 0){
                result += process[i][j];
            } else {
                result += ",";
                result += process[i][j];
            }
        }
        result += "<br>";
    }
    QLabel *label = findChild<QLabel*>("Results");
    label->setText(result);
}

void Demo5::quick_sort(int s, int e, vector<int> &arr, vector<char> &data){
    //base case
    if (e - s <= 0){
        return;
    }
    //begin sorting
    int pivot = arr[e], currentLoc = s, currentPointer = s;
    for (; currentPointer < e; currentPointer++){
        if (arr[currentPointer] <= pivot){
            //swap
            int temp = arr[currentLoc];
            arr[currentLoc] = arr[currentPointer];
            arr[currentPointer] = temp;

            char tempch = data[currentLoc];
            data[currentLoc] = data[currentPointer];
            data[currentPointer] = tempch;

            currentLoc++;
        }
    }
    //put pivot into place
    int temp = arr[currentLoc];
    arr[currentLoc] = arr[currentPointer];
    arr[currentPointer] = temp;

    char tempch = data[currentLoc];
    data[currentLoc] = data[currentPointer];
    data[currentPointer] = tempch;
    //at here, currentLoc = pivot
    pivotPoint.push_back(currentLoc);
    //recursive callchain
    process.push_back(data);
    print();
    quick_sort(s, currentLoc - 1, arr, data);
    quick_sort(currentLoc + 1, e, arr, data);
}

void Demo5::run(){
    string input;
    QLineEdit *inputbox = findChild<QLineEdit*>("Input");
    input = (inputbox->text()).toStdString();
    stringstream inputStream(input);
    char inputChar;
    vector<char> arr;
    vector<int> mappedArr;
    while (inputStream >> inputChar){
        arr.push_back(inputChar);
        if (!(inputStream >> inputChar)){
            break;
        }
    }
    for (auto ch : arr){
        mappedArr.push_back(mapping(ch));
    }
    quick_sort(0, arr.size() - 1, mappedArr, arr);
    //    print(arr);
}
