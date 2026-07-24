#ifndef DEMO3_SCROLLCLASS_H
#define DEMO3_SCROLLCLASS_H

#include

class scrollWidget : public QWidget{
public:
    scrollWidget(QWidget* parent = nullptr) : QWidget(parent){
        setFixedSize(800, 800);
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


#endif // DEMO3_SCROLLCLASS_H
