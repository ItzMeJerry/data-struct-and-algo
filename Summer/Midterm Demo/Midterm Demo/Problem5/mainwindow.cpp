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

bool MainWindow::inSameSubtree(int a, int b){
    for (auto subtree : subtrees){
        bool aexist = false, bexist = false;
        for (auto element : subtree){
            if (element == a){
                aexist = true;
            }
            if (element == b){
                bexist = true;
            }
            if (bexist && aexist){
                return true;
            }
        }
    }
    return false;
}

int MainWindow::containsElement(int e){
    for (int i = 0; i < subtrees.size(); i++){
        for (auto element : subtrees[i]){
            if (element == e){
                return i;
            }
        }
    }
}

void MainWindow::mergeSubtrees(int indexa, int indexb){
    for (auto element : subtrees[indexb]){
        subtrees[indexa].push_back(element);
    }
    subtrees.erase(subtrees.begin() + indexb);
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
    vector<int> allElements;
    for (auto mapElement : map){
        bool flagbegin = false, flagend = false; // detect collision
        for (auto visitElement : allElements){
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
            allElements.push_back(mapElement.cur);
            totalNodes++;
        }
        if (!flagend){
            allElements.push_back(mapElement.next);
            totalNodes++;
        }
    }
    sort(allElements.begin(), allElements.end());
    for (auto element : allElements){
        subtrees.push_back(vector<int>{element});
    }

    while (subtrees.size() != 1){
        for (auto mapElement : map){
            if (!inSameSubtree(mapElement.cur, mapElement.next)){
                int containedBegin = containsElement(mapElement.cur);
                int containedEnd = containsElement(mapElement.next);
                mergeSubtrees(containedBegin, containedEnd);
                resultmap.push_back(mapElement);
            }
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
    for (int i = 0; i < resultmap.size() && i < upperLimit; i++){
        tropology singleResult = resultmap[i];
        pair<int, int> p1 = getCoord(singleResult.cur), p2 = getCoord(singleResult.next);
        painter.drawLine(QPoint(p1.first, p1.second), QPoint(p2.first, p2.second));
        pair<int, int> midpoint = make_pair((p1.first + p2.first) / 2, (p1.second + p2.second) / 2);
        painter.drawText(QPoint(midpoint.first, midpoint.second), QString::number(singleResult.cost));
    }
}
