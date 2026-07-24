#include "mainwindow.h"
#include "./ui_mainwindow.h"
using namespace std;

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    connect(ui->run, &QPushButton::clicked, this, &MainWindow::compute);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::compute() {
    stringstream paths(ui->path->text().replace(",", " ").replace("(", " ").replace(")", " ").toStdString());
    int cost;
    char a, b;
    while (!paths.eof()){
        paths >> a >> b >> cost;
        charList.push_back(a);
        charList.push_back(b);
    }
    sort(charList.begin(), charList.end());
    charList.erase(unique(charList.begin(), charList.end()), charList.end());
    for (int i = 0; i < charList.size(); i++){
        temp.push_back(9999);
    }
    for (int i = 0; i < charList.size(); i++){
        matrix.push_back(temp);
    }
    for (int i = 0; i < charList.size(); i++){
        matrix[i][i] = 0;
    }
    stringstream paths2(ui->path->text().replace(",", " ").replace("(", " ").replace(")", " ").toStdString());
    while (!paths2.eof()){
        paths2 >> a >> b >> cost;
        matrix[distance(charList.begin(), ::find(charList.begin(), charList.end(), a))][distance(charList.begin(), ::find(charList.begin(), charList.end(), b))] = cost;
        matrix[distance(charList.begin(), ::find(charList.begin(), charList.end(), b))][distance(charList.begin(), ::find(charList.begin(), charList.end(), a))] = cost;
    }
    for (int j = 0; j < charList.size(); j++){
        for (int i = 0; i < charList.size(); i++){
            for (int k = 0; k < charList.size(); k++){
                if (i == j || j == k || i == k) continue;
                int newCost = matrix[i][j] + matrix[j][k];
                if (newCost < matrix[i][k]) matrix[i][k] = newCost;
            }
        }
        matrixHistory.push_back(matrix);
    }
    showTable();
}

void MainWindow::showTable() {
    QWidget* contentWidget = new QWidget();
    QVBoxLayout* layout = new QVBoxLayout(contentWidget);
    layout->setSpacing(10); // Space between tables
    layout->setContentsMargins(100, 10, 100, 10); // Left, top, right, bottom margins
    QStringList stringList;
    for (auto c: charList) {
        stringList.push_back(QString(c));
    }
    for (int size = 0; size < matrixHistory.size(); size++){
        QLabel* title = new QLabel(QString("j = %1").arg(size));
        layout->addWidget(title, 0, Qt::AlignCenter);
        QTableWidget *table = new QTableWidget(charList.size(), charList.size(), contentWidget);
        table->setHorizontalHeaderLabels(stringList);
        table->setVerticalHeaderLabels(stringList);
        for (int i = 0; i < charList.size(); i++) {
            table->setColumnWidth(i, 50);
            table->setRowHeight(i, 50);
            for (int j = 0; j < charList.size(); j++) {
                QTableWidgetItem *item = new QTableWidgetItem(QString::fromStdString(to_string(matrixHistory[size][i][j])));
                item->setTextAlignment(Qt::AlignCenter);
                table->setItem(i, j, item);
            }
        }
        table->setFixedSize(charList.size() * 50 + 22, charList.size() * 50 + 23);
        table->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
        layout->addWidget(table, 0, Qt::AlignCenter);
    }
    ui->scrollArea->setWidget(contentWidget);
    ui->scrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    ui->scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    ui->scrollArea->setWidgetResizable(true);
}