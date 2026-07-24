#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QGraphicsView>
#include <QGraphicsScene>
#include <QGraphicsEllipseItem>
#include <QGraphicsLineItem>
#include <QGraphicsTextItem>
#include <QPushButton>
#include <QTextEdit>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QSpinBox>
#include <vector>
#include <limits>

QT_BEGIN_NAMESPACE
class QGraphicsView;
class QGraphicsScene;
QT_END_NAMESPACE

struct Edge {
    int to;
    int weight;
};

class MainWindow : public QMainWindow
{
Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void runDijkstra();
    void resetGraph();
    void loadCustomGraph();
    void loadSampleGraph();

private:
    void setupUI();
    void createSampleGraph();
    void drawGraph();
    void drawNode(int nodeId, double x, double y, const QString& distance);
    void drawEdge(int from, int to, int weight, double x1, double y1, double x2, double y2);
    std::vector<int> dijkstraAlgorithm(int start);
    void generateNodePositions();

    QWidget *centralWidget;
    QGraphicsView *graphicsView;
    QGraphicsScene *scene;
    QTextEdit *resultText;
    QTextEdit *inputText;
    QPushButton *runButton;
    QPushButton *resetButton;
    QPushButton *loadButton;
    QPushButton *sampleButton;
    QSpinBox *startNodeSpinBox;
    QLabel *instructionLabel;
    QLabel *inputLabel;

    // Graph data
    int n; // number of nodes
    std::vector<std::vector<Edge>> graph;
    std::vector<QPointF> nodePositions;
    std::vector<int> distances;

    // Graphics items for updating
    std::vector<QGraphicsEllipseItem*> nodeItems;
    std::vector<QGraphicsTextItem*> nodeLabels;
    std::vector<QGraphicsTextItem*> distanceLabels;
};

#endif // MAINWINDOW_H