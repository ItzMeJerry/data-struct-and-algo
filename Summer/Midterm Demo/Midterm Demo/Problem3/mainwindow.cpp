#include "mainwindow.h"
#include "ui_mainwindow.h"
using namespace std;

#define PI 3.1415926
#define MIDP 600
#define SCALE 200
#define RAD 30
#define ARROWSIZE 10.0
#define LINEDEDUCT 0.9

pair<int, int> calcOffset(pair<int, int> p1, pair<int, int> p2){
    if ((p2.second - p1.second) == 0){
        return make_pair(0, 10);
    }
    if ((p2.first - p1.first) == 0){
        return make_pair(10, 0);
    }
    double slope = (double) (p2.second - p1.second) / (double) (p2.first - p1.first);
    double verticalSlope = -1 / slope;
    return make_pair(10, 10 * verticalSlope);
}

pair<int, int> MainWindow::getCoord(char c){
    int i;
    for (i = 0; i < points.size(); i++){
        if (c == points[i]){
            break;
        }
    }
    return make_pair(pointCoord[i].first, pointCoord[i].second);
}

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

int MainWindow::findIndex(char c, string points){
    for (int i = 0; i < points.size(); i++){
        if (points[i] == c){
            return i;
        }
    }
    return -1;
}

void MainWindow::compute(){
    points = ui->points->text().toStdString();
    for (auto point : points){
        pointsChar.push_back(point);
    }
    string sidesinput = ui->sides->text().toStdString();
    stringstream sidesss(sidesinput);
    char start, end, wastechar;
    int cost;
    string inputStr;
    while (sidesss >> inputStr){
        stringstream tempss(inputStr);
        tempss >> wastechar >> start >> wastechar >> end >> wastechar >> cost >> wastechar;
        sides.push_back(make_tuple(start, end, cost));
    }
    for (int i = 0; i < points.size(); i++){
        vector<int> row(points.size());
        matrix.push_back(row);
    }
    for (auto singleSide : sides){
        matrix[findIndex(get<0>(singleSide), points)][findIndex(get<1>(singleSide), points)] = get<2>(singleSide);
    }
    for (int i = 0; i < points.size(); i++){
        pointCoord.push_back(make_pair(sin((2 * PI) / points.size() * i) * SCALE + MIDP, cos((2 * PI) / points.size() * i) * SCALE + MIDP));
    }
    update();
}

void MainWindow::paintEvent(QPaintEvent* event){
    QPainter painter(this);
    QStringList l;
    for (auto pointChar : pointsChar){
        l << QString(pointChar);
    }
    ui->matrix->setRowCount(matrix.size());
    ui->matrix->setColumnCount(matrix.size());
    ui->matrix->setHorizontalHeaderLabels(l);
    ui->matrix->setVerticalHeaderLabels(l);
    for (int x = 0; x < matrix.size(); x++){
        for (int y = 0; y < matrix.size(); y++){
            ui->matrix->setItem(y, x, new QTableWidgetItem(QString::number(matrix[y][x])));
        }
    }
    ui->matrix->update();
    for (int i = 0; i < points.size(); i++){
        painter.drawEllipse(QPoint(pointCoord[i].first, pointCoord[i].second), RAD, RAD);
        painter.drawText(pointCoord[i].first, pointCoord[i].second, QString::fromStdString(string(1, points[i])));
    }
    vector<pair<char, char>> visited;
    for (int i = 0; i < sides.size(); i++){
        bool revisited = false;
        for (auto visitedSide : visited){
            if ((visitedSide == make_pair(get<0>(sides[i]), get<1>(sides[i]))) || (visitedSide == make_pair(get<1>(sides[i]), get<0>(sides[i])))){
                revisited = true;
            }
        }
        pair<int, int> p1 = getCoord(get<0>(sides[i])), p2 = getCoord(get<1>(sides[i]));
        p2 = make_pair(p1.first + LINEDEDUCT * (p2.first - p1.first), p1.second + LINEDEDUCT * (p2.second - p1.second));
        if (revisited){
            pair<int, int> offset = calcOffset(p1, p2);
            p1 = make_pair(p1.first + offset.first, p1.second + offset.second);
            p2 = make_pair(p2.first + offset.first, p2.second + offset.second);
        } else {
            visited.push_back(make_pair(get<0>(sides[i]), get<1>(sides[i])));
        }
        painter.drawLine(QPoint(p1.first, p1.second), QPoint(p2.first, p2.second));
        pair<int, int> midpoint = make_pair((p1.first + p2.first) / 2, (p1.second + p2.second) / 2);
        painter.drawText(QPoint(midpoint.first, midpoint.second), QString::number(get<2>(sides[i])));
        double angle = atan2(p2.second - p1.second, p2.first - p1.first);
        pair<int, int> arrowPoint1 = make_pair(p2.first - ARROWSIZE * cos(angle + PI / 6), p2.second - ARROWSIZE * sin(angle + PI / 6));
        pair<int, int> arrowPoint2 = make_pair(p2.first - ARROWSIZE * cos(angle - PI / 6), p2.second - ARROWSIZE * sin(angle - PI / 6));
        painter.drawLine(QPoint(arrowPoint1.first, arrowPoint1.second), QPoint(p2.first, p2.second));
        painter.drawLine(QPoint(arrowPoint2.first, arrowPoint2.second), QPoint(p2.first, p2.second));
    }
}
