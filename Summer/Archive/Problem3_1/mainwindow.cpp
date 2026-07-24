#include "mainwindow.h"
#include "./ui_mainwindow.h"
using namespace std;

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    connect(ui->run, &QPushButton::clicked, this, &MainWindow::compute);
    connect(ui->prev, &QPushButton::clicked, this, &MainWindow::prev);
    connect(ui->next, &QPushButton::clicked, this, &MainWindow::next);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::compute() {
    vector<point> points;
    vector<point> resPoints;
    int x, y;
    stringstream textInput((ui->points->toPlainText()).toStdString());
    while (!textInput.eof()){
        textInput >> x >> y;
        points.push_back(point{(double)x, (double)y});
    }
    allPoint = points;
    point startpoint = {INFINITY, INFINITY};
    int index;
    for (int i = 0; i < points.size(); i++){
        point p = points[i];
        if (p.y < startpoint.y){
            startpoint = p;
            index = i;
        }
    }
    points.erase(points.begin() + index);
    sort(points.begin(), points.end(), [startpoint](point a, point b){
        double citaa = atan2(startpoint.y - a.y, startpoint.x - a.x);
        double citab = atan2(startpoint.y - b.y, startpoint.x - b.x);
        if (citaa < citab){
            return true;
        }
        return false;
    });
    resPoints.push_back(startpoint);
    for (auto p : points){
        resPoints.push_back(p);
        if (resPoints.size() <= 3){
            resPointsHistory.push_back(resPoints);
            continue;
        }
        line lastLine(startpoint, resPoints[resPoints.size() - 1]);
        for (int i = resPoints.size() - 2; i >= 2; i--){
            line a(resPoints[i], resPoints[i - 1]);
            point intersec = solveEqu(lastLine, a);
            if (inIntersec(lastLine.pa, lastLine.pb, intersec)){
                resPoints.erase(resPoints.begin() + i);
            }
        }
        resPointsHistory.push_back(resPoints);
    }
    paintCanvas(resPoints);
    currentIrritation = resPointsHistory.size() - 1;
}

point MainWindow::solveEqu(line la, line lb) {
    double a, b, c, d, e, f;
    a = la.a * lb.a;
    b = la.b * lb.a;
    c = la.c * lb.a;
    d = lb.a * la.a;
    e = lb.b * la.a;
    f = lb.c * la.a;
    double deltay = b - e;
    double deltac = (c - f) - 2 *(c - f);
    double y = deltac / deltay;
    double temp = (la.b * y + la.c) - 2 * (la.b * y + la.c);
    double x = temp / la.a;
    return point{x, y};
}

bool MainWindow::inIntersec(point a, point b, point inRange) {
    point leftup = point{min(a.x, a.y), min(b.x, b.y)};
    point rightDown = point{max(a.x, a.y), max(b.x, b.y)};
    if (leftup.x <= inRange.x && inRange.x <= rightDown.x && leftup.y <= inRange.y && inRange.y <= rightDown.y){
        return true;
    }
    return false;
}

void MainWindow::paintCanvas(std::vector<point> points) {
    int minX = INT_MAX, minY = INT_MAX, maxX = INT_MIN, maxY = INT_MIN, scaler = 1;
    double xmid, ymid;
    for (auto point : points){
        if (point.x > maxX) maxX = point.x;
        if (point.x < minX) minX = point.x;
        if (point.y > maxY) maxY = point.y;
        if (point.y < minY) minY = point.y;
    }
    QWidgetMod* contentWidget = new QWidgetMod();
    xmid = ((double)maxX + (double)minX) / 2;
    ymid = ((double)maxY + (double)minY) / 2;
    if (abs(maxX - minX) < 1000 || abs(maxY - minY) < 1000){
        scaler = min(1000 / abs(maxX - minX), 1000 / abs(maxY - minY));
    }
    contentWidget->setFixedSize(max(abs(maxX - minX) * scaler + 20, abs(maxY - minY) * scaler + 20), max(abs(maxX - minX) * scaler + 20, abs(maxY - minY) * scaler + 20));
    int offset = max(abs(maxX - minX) * scaler + 20, abs(maxY - minY) * scaler + 20) / 2;
    vector<QPoint> calibratedPoints;
    vector<QPoint> allCalibratedPoints;
    for (auto point : points){
        double calibratedX = (point.x - xmid) * (double)scaler + offset;
        double calibratedY = max(abs(maxX - minX) * scaler + 20, abs(maxY - minY) * scaler + 20) - ((point.y - ymid) * (double)scaler + offset);
        calibratedPoints.push_back(QPoint(static_cast<int>(calibratedX), static_cast<int>(calibratedY)));
    }
    for (auto point : allPoint){
        double calibratedX = (point.x - xmid) * (double)scaler + offset;
        double calibratedY = max(abs(maxX - minX) * scaler + 20, abs(maxY - minY) * scaler + 20) - ((point.y - ymid) * (double)scaler + offset);
        allCalibratedPoints.push_back(QPoint(static_cast<int>(calibratedX), static_cast<int>(calibratedY)));
    }
    contentWidget->processUpdate(points, calibratedPoints, allPoint, allCalibratedPoints);
    ui->scrollArea->setWidget(contentWidget);
    ui->scrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    ui->scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    ui->scrollArea->setWidgetResizable(false);
}

void MainWindow::prev() {
    currentIrritation--;
    paintCanvas(resPointsHistory[currentIrritation]);
}

void MainWindow::next() {
    currentIrritation++;
    paintCanvas(resPointsHistory[currentIrritation]);
}

void QWidgetMod::processUpdate(std::vector<point> passPoints, std::vector<QPoint> passCalibratedPoints, std::vector<point> allPoint, std::vector<QPoint> allCalibratedPoint) {
    points = passPoints;
    calibratedPoints = passCalibratedPoints;
    allPoints = allPoint;
    allCalibratedPoints = allCalibratedPoint;
    update();
}

void QWidgetMod::paintEvent(QPaintEvent *event) {
    QPainter painter(this);
    painter.setBrush(QBrush(Qt::blue));
    for (auto point : allCalibratedPoints){
        painter.drawEllipse(point, 5, 5);
    }
    painter.setPen(QPen(Qt::red));
    for (int i = 0; i < points.size() - 1; i++){
        painter.drawLine(calibratedPoints[i], calibratedPoints[i + 1]);
    }
    painter.drawLine(calibratedPoints[calibratedPoints.size() - 1], calibratedPoints[0]);
    painter.setPen(QPen(Qt::black));
    painter.setFont(QFont("Arial", 10));
    for (int i = 0; i < allPoints.size(); i++){
        painter.drawText(allCalibratedPoints[i] + QPoint(5, 5), QString("(%1, %2)").arg(allPoints[i].x).arg(allPoints[i].y));
    }
}
