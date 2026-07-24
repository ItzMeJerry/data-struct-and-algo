#include <QApplication>
#include <QWidget>
#include <QPainter>
#include <QTimer>

class KochFractal : public QWidget {
public:
    KochFractal(QWidget* parent = nullptr) : QWidget(parent), maxDepth(4) {
        setFixedSize(800, 600);
    }

protected:
    void paintEvent(QPaintEvent*) override {
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);

        // Initial triangle
        QPointF p1(width() / 4, height() * 3 / 4);
        QPointF p2(width() * 3 / 4, height() * 3 / 4);
        QPointF p3((p1.x() + p2.x()) / 2, height() / 4);

        drawKochLine(painter, p1, p2, maxDepth);
        drawKochLine(painter, p2, p3, maxDepth);
        drawKochLine(painter, p3, p1, maxDepth);
    }

private:
    int maxDepth;

    void drawKochLine(QPainter& painter, const QPointF& p1, const QPointF& p2, int depth) {
        if (depth == 0) {
            painter.drawLine(p1, p2);
            return;
        }

        QPointF pA = p1 + (p2 - p1) / 3;
        QPointF pC = p1 + 2 * (p2 - p1) / 3;

        double angle = M_PI / 3.0;
        QPointF pB(pA.x() + (pC.x() - pA.x()) * cos(angle) - (pC.y() - pA.y()) * sin(angle),
                   pA.y() + (pC.x() - pA.x()) * sin(angle) + (pC.y() - pA.y()) * cos(angle));

        drawKochLine(painter, p1, pA, depth - 1);
        drawKochLine(painter, pA, pB, depth - 1);
        drawKochLine(painter, pB, pC, depth - 1);
        drawKochLine(painter, pC, p2, depth - 1);
    }
};

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    KochFractal fractalWindow;
    fractalWindow.show();

    return app.exec();
}
