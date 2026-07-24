#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
}

MainWindow::~MainWindow()
{
    delete ui;
}

double map(int value, int min1, int max1, double min2, double max2) {
    return min2 + (max2 - min2) * (value - min1) / (max1 - min1);
}

void MainWindow::paintEvent(QPaintEvent *event){
    QPainter painter(this);
    int width = this->width();
    int height = this->height();
    int max_iterations = 300;

    for (int i = 0; i < width; i++){
        for (int j = 0; j < height; j++){
            double x0 = map(i, 0, width, -2.0, 2.0);
            double y0 = map(j, 0, height, -2.0, 2.0);

            double zx = 0.0, zy = 0.0;
            double cx = x0, cy = y0;
            int k;
            for (k = 0; k < max_iterations; k++) {
                double zx_new = zx * zx - zy * zy + cx;
                zy = 2.0 * zx * zy + cy;
                zx = zx_new;
                if (zx * zx + zy * zy > 4.0) break;
            }

            if (k < 10){
                painter.setPen(QColor(0, 0, 255));
            } else if(k < 20){
                painter.setPen(QColor(0, 255, 0));
            } else if(k < 30){
                painter.setPen(QColor(255, 0, 0));
            } else {
                painter.setPen(QColor(0, 0, 0));
            }
            //painter.setPen(QColor(0, color, color));
            painter.drawPoint(i, j);
        }
    }

}
