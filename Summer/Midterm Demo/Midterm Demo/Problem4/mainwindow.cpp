#include "mainwindow.h"
#include "ui_mainwindow.h"
using namespace std;

#define PI 3.1415926
#define MIDP 600
#define SCALE 200
#define RAD 30

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    connect(ui->calculate, &QPushButton::clicked, this, &MainWindow::compute);
    connect(&timer, &QTimer::timeout, this, &MainWindow::onTimeout);
    timer.setInterval(3000);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::onTimeout(){
    upperLimit++;
    update();
}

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
        map.push_back(tropology{cost, start, end});
    }
    sort(map.begin(), map.end(), [](tropology a, tropology b){
        return a.cost < b.cost;
    });
    {
        vector<int> visit;
        for (auto mapElement : map){
            bool flagbegin = false, flagend = false; // detect collision
            for (auto visitElement : visit){
                if (visitElement == mapElement.cur){
                    flagbegin = true;
                }
                if (visitElement == mapElement.next){
                    flagend = true;
                }
                if (flagbegin && flagend){
                    break;
                }
            }
            if (!flagbegin){
                visit.push_back(mapElement.cur);
                totalNodes++;
            }
            if (!flagend){
                visit.push_back(mapElement.next);
                totalNodes++;
            }
        }
    }
    // result.push_back(map[findIndex(ui->starting->text().toStdString()[0], points)]);
    // visitmap.push_back(map[findIndex(ui->starting->text().toStdString()[0], points)].cur);
    // visitmap.push_back(map[findIndex(ui->starting->text().toStdString()[0], points)].next);
    // sort(visitmap.begin(), visitmap.end());
    // map.erase(map.begin() + findIndex(ui->starting->text().toStdString()[0], points));
    visitmap.push_back(ui->starting->text().toStdString()[0]);

    while (visitmap.size() < totalNodes){
        //int i = 0;
        for (auto mapElement : map){
            //TODO: change checking to DFS
            bool flagbegin = false, flagend = false;
            for (auto visitElement : visitmap){
                if (visitElement == mapElement.cur){
                    flagbegin = true;
                }
                if (visitElement == mapElement.next){
                    flagend = true;
                }
                if (flagbegin && flagend){
                    break;
                }
            }
            if ((flagbegin && flagend) || (!flagbegin && !flagend)){
                //i++;
                continue;
            }
            result.push_back(mapElement);
            visitmap.push_back(mapElement.cur);
            visitmap.push_back(mapElement.next);
            sort(visitmap.begin(), visitmap.end());
            visitmap.erase(unique(visitmap.begin(), visitmap.end()), visitmap.end());
            break;
        }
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
    timer.start();
    update();
}


void MainWindow::paintEvent(QPaintEvent* event){
    QPainter painter(this);
    QStringList l;
    for (auto pointChar : pointsChar){
        l << QString(pointChar);
    }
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
    }
    painter.setPen(QPen(Qt::red));
    for (int i = 0; i < result.size() && i < upperLimit; i++){
        tropology singleResult = result[i];
        pair<int, int> p1 = getCoord(singleResult.cur), p2 = getCoord(singleResult.next);
        painter.drawLine(QPoint(p1.first, p1.second), QPoint(p2.first, p2.second));
        pair<int, int> midpoint = make_pair((p1.first + p2.first) / 2, (p1.second + p2.second) / 2);
        painter.drawText(QPoint(midpoint.first, midpoint.second), QString::number(singleResult.cost));
    }
}
