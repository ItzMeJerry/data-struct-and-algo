#include "mainwindow.h"
#include <QApplication>
#include <QGraphicsEllipseItem>
#include <QGraphicsLineItem>
#include <QGraphicsTextItem>
#include <QBrush>
#include <QPen>
#include <QFont>
#include <queue>
#include <algorithm>
#include <QDebug>
#include <cmath>

MainWindow::MainWindow(QWidget *parent)
        : QMainWindow(parent)
        , centralWidget(nullptr)
        , graphicsView(nullptr)
        , scene(nullptr)
        , resultText(nullptr)
        , inputText(nullptr)
        , runButton(nullptr)
        , resetButton(nullptr)
        , loadButton(nullptr)
        , sampleButton(nullptr)
        , startNodeSpinBox(nullptr)
        , instructionLabel(nullptr)
        , inputLabel(nullptr)
        , n(5)
{
    setupUI();
    createSampleGraph();
    drawGraph();
}

MainWindow::~MainWindow()
{
}

void MainWindow::setupUI()
{
    centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    // Create main layout
    QHBoxLayout *mainLayout = new QHBoxLayout(centralWidget);

    // Left side - Input and Graph visualization
    QVBoxLayout *leftLayout = new QVBoxLayout();

    // Input section
    inputLabel = new QLabel("Graph Input (format: n m s, then m lines of 'from to weight'):", this);
    inputText = new QTextEdit(this);
    inputText->setMaximumHeight(120);
    inputText->setPlainText("5 6 1\n1 2 2\n1 3 5\n2 3 1\n2 4 2\n3 5 1\n4 5 2");

    // Input control buttons
    QHBoxLayout *inputControlLayout = new QHBoxLayout();
    loadButton = new QPushButton("Load Graph", this);
    sampleButton = new QPushButton("Load Sample", this);

    inputControlLayout->addWidget(loadButton);
    inputControlLayout->addWidget(sampleButton);
    inputControlLayout->addStretch();

    // Graphics view for the graph
    scene = new QGraphicsScene(this);
    graphicsView = new QGraphicsView(scene, this);
    graphicsView->setMinimumSize(500, 350);
    graphicsView->setRenderHint(QPainter::Antialiasing);

    // Algorithm control panel
    QHBoxLayout *controlLayout = new QHBoxLayout();

    instructionLabel = new QLabel("Start Node:", this);
    startNodeSpinBox = new QSpinBox(this);
    startNodeSpinBox->setMinimum(1);
    startNodeSpinBox->setMaximum(10);
    startNodeSpinBox->setValue(1);

    runButton = new QPushButton("Run Dijkstra", this);
    resetButton = new QPushButton("Reset Results", this);

    controlLayout->addWidget(instructionLabel);
    controlLayout->addWidget(startNodeSpinBox);
    controlLayout->addWidget(runButton);
    controlLayout->addWidget(resetButton);
    controlLayout->addStretch();

    leftLayout->addWidget(inputLabel);
    leftLayout->addWidget(inputText);
    leftLayout->addLayout(inputControlLayout);
    leftLayout->addWidget(graphicsView);
    leftLayout->addLayout(controlLayout);

    // Right side - Results
    QVBoxLayout *rightLayout = new QVBoxLayout();

    QLabel *resultLabel = new QLabel("Dijkstra Results:", this);
    resultText = new QTextEdit(this);
    resultText->setMaximumWidth(300);
    resultText->setMinimumWidth(250);
    resultText->setReadOnly(true);

    rightLayout->addWidget(resultLabel);
    rightLayout->addWidget(resultText);

    // Add layouts to main layout
    mainLayout->addLayout(leftLayout, 2);
    mainLayout->addLayout(rightLayout, 1);

    // Connect signals
    connect(runButton, &QPushButton::clicked, this, &MainWindow::runDijkstra);
    connect(resetButton, &QPushButton::clicked, this, &MainWindow::resetGraph);
    connect(loadButton, &QPushButton::clicked, this, &MainWindow::loadCustomGraph);
    connect(sampleButton, &QPushButton::clicked, this, &MainWindow::loadSampleGraph);

    setWindowTitle("Dijkstra's Algorithm Visualization");
    resize(900, 700);
}

void MainWindow::createSampleGraph()
{
    // Initialize graph with 5 nodes (matching the example)
    n = 5;
    graph.clear();
    graph.resize(n + 1); // 1-indexed

    // Clear existing graph
    for (int i = 0; i <= n; i++) {
        graph[i].clear();
    }

    // Add edges based on the sample input
    // 1 -> 2 (weight 2)
    graph[1].push_back({2, 2});
    // 1 -> 3 (weight 5)
    graph[1].push_back({3, 5});
    // 2 -> 3 (weight 1)
    graph[2].push_back({3, 1});
    // 2 -> 4 (weight 2)
    graph[2].push_back({4, 2});
    // 3 -> 5 (weight 1)
    graph[3].push_back({5, 1});
    // 4 -> 5 (weight 2)
    graph[4].push_back({5, 2});

    generateNodePositions();
    distances.resize(n + 1, -1);

    // Update UI
    startNodeSpinBox->setMaximum(n);
}

void MainWindow::drawGraph()
{
    scene->clear();
    nodeItems.clear();
    nodeLabels.clear();
    distanceLabels.clear();

    nodeItems.resize(n + 1);
    nodeLabels.resize(n + 1);
    distanceLabels.resize(n + 1);

    // Draw edges first (so they appear behind nodes)
    for (int from = 1; from <= n; from++) {
        for (const Edge& edge : graph[from]) {
            int to = edge.to;
            int weight = edge.weight;

            QPointF fromPos = nodePositions[from];
            QPointF toPos = nodePositions[to];

            drawEdge(from, to, weight, fromPos.x(), fromPos.y(), toPos.x(), toPos.y());
        }
    }

    // Draw nodes
    for (int i = 1; i <= n; i++) {
        QString distanceStr = (distances[i] == -1) ? "∞" : QString::number(distances[i]);
        drawNode(i, nodePositions[i].x(), nodePositions[i].y(), distanceStr);
    }

    // Set scene rectangle
    scene->setSceneRect(0, 0, 500, 350);
}

void MainWindow::drawNode(int nodeId, double x, double y, const QString& distance)
{
    // Node circle
    QGraphicsEllipseItem* nodeItem = scene->addEllipse(x - 25, y - 25, 50, 50);
    nodeItem->setBrush(QBrush(QColor(173, 216, 230))); // Light blue
    nodeItem->setPen(QPen(Qt::black, 2));
    nodeItems[nodeId] = nodeItem;

    // Node label (node number)
    QGraphicsTextItem* nodeLabel = scene->addText(QString::number(nodeId));
    nodeLabel->setPos(x - 8, y - 12);
    nodeLabel->setFont(QFont("Arial", 12, QFont::Bold));
    nodeLabels[nodeId] = nodeLabel;

    // Distance label
    QGraphicsTextItem* distanceLabel = scene->addText(distance);
    distanceLabel->setPos(x - 10, y + 30);
    distanceLabel->setFont(QFont("Arial", 10));
    distanceLabel->setDefaultTextColor(Qt::red);
    distanceLabels[nodeId] = distanceLabel;
}

void MainWindow::drawEdge(int from, int to, int weight, double x1, double y1, double x2, double y2)
{
    // Calculate arrow position
    double dx = x2 - x1;
    double dy = y2 - y1;
    double length = sqrt(dx * dx + dy * dy);

    // Normalize direction
    dx /= length;
    dy /= length;

    // Adjust start and end points to node boundaries
    double startX = x1 + dx * 25;
    double startY = y1 + dy * 25;
    double endX = x2 - dx * 25;
    double endY = y2 - dy * 25;

    // Draw line
    QGraphicsLineItem* line = scene->addLine(startX, startY, endX, endY);
    line->setPen(QPen(Qt::black, 2));

    // Draw arrowhead
    double arrowLength = 10;
    double arrowAngle = M_PI / 6; // 30 degrees

    double arrowX1 = endX - arrowLength * cos(atan2(dy, dx) - arrowAngle);
    double arrowY1 = endY - arrowLength * sin(atan2(dy, dx) - arrowAngle);
    double arrowX2 = endX - arrowLength * cos(atan2(dy, dx) + arrowAngle);
    double arrowY2 = endY - arrowLength * sin(atan2(dy, dx) + arrowAngle);

    scene->addLine(endX, endY, arrowX1, arrowY1, QPen(Qt::black, 2));
    scene->addLine(endX, endY, arrowX2, arrowY2, QPen(Qt::black, 2));

    // Draw weight label
    double midX = (startX + endX) / 2;
    double midY = (startY + endY) / 2;

    QGraphicsTextItem* weightLabel = scene->addText(QString::number(weight));
    weightLabel->setPos(midX - 5, midY - 20);
    weightLabel->setFont(QFont("Arial", 10, QFont::Bold));
    weightLabel->setDefaultTextColor(Qt::blue);
}

std::vector<int> MainWindow::dijkstraAlgorithm(int start)
{
    std::vector<int> dist(n + 1, std::numeric_limits<int>::max());
    std::vector<bool> visited(n + 1, false);

    // Priority queue: pair<distance, node>
    std::priority_queue<std::pair<int, int>, std::vector<std::pair<int, int>>, std::greater<std::pair<int, int>>> pq;

    dist[start] = 0;
    pq.push({0, start});

    while (!pq.empty()) {
        int u = pq.top().second;
        pq.pop();

        if (visited[u]) continue;
        visited[u] = true;

        for (const Edge& edge : graph[u]) {
            int v = edge.to;
            int weight = edge.weight;

            if (dist[u] + weight < dist[v]) {
                dist[v] = dist[u] + weight;
                pq.push({dist[v], v});
            }
        }
    }

    // Convert unreachable nodes to -1
    for (int i = 1; i <= n; i++) {
        if (dist[i] == std::numeric_limits<int>::max()) {
            dist[i] = -1;
        }
    }

    return dist;
}

void MainWindow::runDijkstra()
{
    int startNode = startNodeSpinBox->value();

    // Run Dijkstra's algorithm
    distances = dijkstraAlgorithm(startNode);

    // Update the graph visualization
    drawGraph();

    // Update result text
    QString result = QString("Dijkstra's Algorithm from node %1:\n\n").arg(startNode);
    for (int i = 1; i <= n; i++) {
        result += QString("Distance to node %1: %2\n")
                .arg(i)
                .arg(distances[i] == -1 ? "-1 (unreachable)" : QString::number(distances[i]));
    }

    resultText->setText(result);

    // Highlight start node
    if (nodeItems[startNode]) {
        nodeItems[startNode]->setBrush(QBrush(QColor(144, 238, 144))); // Light green
    }
}

void MainWindow::resetGraph()
{
    // Reset distances
    for (int i = 1; i <= n; i++) {
        distances[i] = -1;
    }

    // Redraw graph
    drawGraph();

    // Clear result text
    resultText->clear();
}

void MainWindow::loadCustomGraph()
{
    QString input = inputText->toPlainText().trimmed();
    QStringList lines = input.split('\n');

    if (lines.isEmpty()) {
        resultText->setText("Error: Empty input!");
        return;
    }

    // Parse first line: n m s
    QStringList firstLine = lines[0].split(' ');
    if (firstLine.size() < 3) {
        resultText->setText("Error: First line should contain 'n m s' (nodes, edges, start)!");
        return;
    }

    bool ok1, ok2;
    n = firstLine[0].toInt(&ok1);
    int m = firstLine[1].toInt(&ok2);

    if (!ok1 || !ok2 || n <= 0 || m < 0) {
        resultText->setText("Error: Invalid n or m values!");
        return;
    }

    if (n > 10) {
        resultText->setText("Error: Maximum 10 nodes supported for visualization!");
        return;
    }

    // Initialize graph
    graph.clear();
    graph.resize(n + 1);

    // Parse edges
    for (int i = 1; i <= m && i < lines.size(); i++) {
        QStringList edgeParts = lines[i].split(' ');
        if (edgeParts.size() < 3) {
            resultText->setText(QString("Error: Edge line %1 should contain 'from to weight'!").arg(i));
            return;
        }

        bool ok3, ok4, ok5;
        int from = edgeParts[0].toInt(&ok3);
        int to = edgeParts[1].toInt(&ok4);
        int weight = edgeParts[2].toInt(&ok5);

        if (!ok3 || !ok4 || !ok5) {
            resultText->setText(QString("Error: Invalid edge values at line %1!").arg(i));
            return;
        }

        if (from < 1 || from > n || to < 1 || to > n) {
            resultText->setText(QString("Error: Node indices must be between 1 and %1!").arg(n));
            return;
        }

        if (weight <= 0) {
            resultText->setText("Error: Edge weights must be positive!");
            return;
        }

        graph[from].push_back({to, weight});
    }

    generateNodePositions();
    distances.resize(n + 1, -1);

    // Update UI
    startNodeSpinBox->setMaximum(n);
    drawGraph();

    resultText->setText(QString("Graph loaded successfully!\nNodes: %1, Edges: %2").arg(n).arg(m));
}

void MainWindow::loadSampleGraph()
{
    inputText->setPlainText("5 6 1\n1 2 2\n1 3 5\n2 3 1\n2 4 2\n3 5 1\n4 5 2");
    loadCustomGraph();
}

void MainWindow::generateNodePositions()
{
    nodePositions.clear();
    nodePositions.resize(n + 1);

    if (n == 5) {
        // Use the original positions for the sample graph
        nodePositions[1] = QPointF(50, 250);   // Node 1 (bottom left)
        nodePositions[2] = QPointF(150, 150);  // Node 2 (middle left)
        nodePositions[3] = QPointF(250, 300);  // Node 3 (bottom center)
        nodePositions[4] = QPointF(200, 50);   // Node 4 (top center)
        nodePositions[5] = QPointF(400, 150);  // Node 5 (right)
    } else {
        // Generate circular positions for other graph sizes
        double centerX = 250;
        double centerY = 175;
        double radius = std::min(150.0, 200.0 / n);

        for (int i = 1; i <= n; i++) {
            double angle = 2 * M_PI * (i - 1) / n - M_PI/2; // Start from top
            double x = centerX + radius * cos(angle);
            double y = centerY + radius * sin(angle);
            nodePositions[i] = QPointF(x, y);
        }
    }
}