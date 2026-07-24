#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTableWidget>
#include <QVBoxLayout>
#include <QGraphicsView>
#include <QGraphicsScene>
#include <sstream>
#include <cmath>

QT_BEGIN_NAMESPACE
namespace Ui {
    class MainWindow;
}
QT_END_NAMESPACE

class point{
public:
    double x, y;
};

class line{
public:
    double a, b, c;
    double cita;
    point pa, pb;
    line(point pointa, point pointb){
        a = pointb.y - pointa.y;
        double tempb = pointb.x - pointa.x;
        b = tempb - 2*tempb;
        c = pointb.x * pointa.y - pointa.x * pointb.y;
        cita = atan2(pointb.y - pointa.y, pointb.x - pointa.x);
        pa = pointa;
        pb = pointb;
    }
};

class QWidgetMod : public QWidget
{
public:
    void paintEvent(QPaintEvent *event) override;
    void processUpdate(std::vector<point> passPoints, std::vector<QPoint> passCalibratedPoints, std::vector<point> allPoint, std::vector<QPoint> allCalibratedPoints);
    std::vector<point> points;
    std::vector<QPoint> calibratedPoints;
    std::vector<QPoint> allCalibratedPoints;
    std::vector<point> allPoints;
};

class MainWindow : public QMainWindow
{
Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    void compute();
    point solveEqu(line la, line lb);
    void prev();
    void next();
    bool inIntersec(point a, point b, point inRange);
    void paintCanvas(std::vector<point> points);
    std::vector<std::vector<point>> resPointsHistory;
    int currentIrritation;
    std::vector<point> allPoint;

private:
    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
