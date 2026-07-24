#define GAP 10
#include "demo3.h"
#include "ui_demo3.h"
#include <sstream>
#include <QPainter>
#include <QWidget>
using namespace std;

vector<vector<int>> Demo3::process;

class scrollWidget : public QWidget{
public:
    scrollWidget(QWidget* parent = nullptr) : QWidget(parent){
        setFixedSize(10000, 10000);
    }
protected:
    void paintEvent(QPaintEvent *event) override{
        QPainter painter(this);
        int y = 160;
        painter.setFont(QFont("Arial", 11));
        for (const auto &history : Demo3::process){
            int x = GAP;
            for (auto data : history){
                x += data * 7;
                painter.setBrush(QBrush(Qt::blue, Qt::SolidPattern));
                painter.setPen(QPen(Qt::black, 2));
                painter.drawEllipse(QPointF(x, y), data * 7, data * 7);
                painter.setPen(QPen(Qt::white, 3));
                painter.drawText(QPointF(x - 2, y + 3), to_string(data).c_str());
                x += data * 7 + GAP;
            }
            y += 150;
        }
    }
};

Demo3::Demo3(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Demo3)
{
    ui->setupUi(this);
    QPushButton *button = findChild<QPushButton*>("Start");
    connect(button, &QPushButton::clicked, this, &Demo3::run);
    scrollField = new scrollWidget();
    QScrollArea *scrollArea = findChild<QScrollArea*>("Result");
    scrollArea->setWidgetResizable(true);
    scrollArea->setWidget((scrollWidget*)scrollField);
}

Demo3::~Demo3()
{
    delete ui;
}

void Demo3::paintEvent(QPaintEvent *event){

}

void Demo3::bubble_sort(vector<int> &arr, int len, void* widget){
    bool flag = false; // true = can proceed, false = cannot proceed and need further comparsions
    while (!flag){
        flag = true;
        for (int i = 1; i < len; i++){
            if (arr[i - 1] < arr[i]){
                flag = false;
                int temp = arr[i];
                arr[i] = arr[i - 1];
                arr[i - 1] = temp;
                process.push_back(arr);
                ((scrollWidget*)widget)->update();
            }
        }
    }
}

void Demo3::run(){
    QLineEdit *inputData = findChild<QLineEdit*>("Input");
    string input = inputData->text().toStdString();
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
    datas = dataNum;
    bubble_sort(datas, datas.size(), scrollField);
}
