#include "mainwindow.h"
#include "ui_mainwindow.h"

using namespace std;

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    QPushButton *button = findChild<QPushButton*>("Start");
    connect(button, &QPushButton::clicked, this, &MainWindow::run);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::delay(int milisec){
    QTime dieTime= QTime::currentTime().addSecs(1);
    while (QTime::currentTime() < dieTime)
        QCoreApplication::processEvents(QEventLoop::AllEvents, 100);
}

vector<string> MainWindow::split(string &str, char seperator){
    vector<string> results;
    istringstream input(str);
    string result;
    while (getline(input, result, seperator)){
        results.push_back(result);
    }
    return results;
}

int MainWindow::resolveHeight(node* target){
    int leftHeight, rightHeight;
    if (target->left == nullptr){
        leftHeight = -1;
    } else {
        leftHeight = target->left->height;
    }
    if (target->right == nullptr){
        rightHeight = -1;
    } else {
        rightHeight = target->right->height;
    }
    return max(leftHeight, rightHeight) + 1;
}

int MainWindow::balFactor(node* target){
    int leftHeight, rightHeight;
    if (target->left == nullptr){
        leftHeight = -1;
    } else {
        leftHeight = target->left->height;
    }
    if (target->right == nullptr){
        rightHeight = -1;
    } else {
        rightHeight = target->right->height;
    }
    return rightHeight - leftHeight;
}

// TODO: do not modify anything that points to a null space(if it is repointed)
node* MainWindow::calHeight(node* ass){
    bool changed = false;
    ass->height = resolveHeight(ass);
    do{
        changed = false;
        ass = ass->mum;
        int bf = balFactor(ass);
        if (bf < -1){
            changed = true;
            if (balFactor(ass->left) == -1){
                //do LL
                node *p = ass, *q = p->left, *qr = q->right, *mum = ass->mum;
                q->right = p;
                p->left = qr;
                p->mum = q;
                q->mum = mum;
                if (qr != nullptr){
                    qr->mum = p;
                }
                p->height = resolveHeight(p);
                q->height = resolveHeight(q);
                if (mum != nullptr){
                    if (mum->left == p){
                        mum->left = q;
                    } else {
                        mum->right = q;
                    }
                }
                ass = q;
            } else {
                // balFactor(ass->left) == 1 do LR
                node *p = ass, *q = p->left, *r = q->right, *rl = r->left, *rr = r->right, *mum = ass->mum;
                r->left = q;
                r->right = p;
                q->right = rl;
                p->left = rr;
                q->mum = r;
                p->mum = r;
                r->mum = mum;
                if (rl != nullptr){
                    rl->mum = q;
                }
                if (rr != nullptr){
                    rr->mum = p;
                }
                r->height = resolveHeight(r);
                q->height = resolveHeight(q);
                p->height = resolveHeight(p);
                if (mum != nullptr) {
                    if (mum->left == p) {
                        mum->left = r;
                    } else {
                        mum->right = r;
                    }
                }
                ass = r;
            }
        } else if (bf > 1){
            changed = true;
            if (balFactor(ass->right) == 1){
                //do RR
                node *p = ass, *q = p->right, *pl = p->left, *ql = q->left, *qr = q->right, *mum = ass->mum;
                q->left = p;
                p->right = ql;
                p->mum = q;
                q->mum = mum;
                if (ql != nullptr) {
                    ql->mum = p;
                }
                p->height = resolveHeight(p);
                q->height = resolveHeight(q);
                if (mum != nullptr) {
                    if (mum->left == p) {
                        mum->left = q;
                    } else {
                        mum->right = q;
                    }
                }
                ass = q;
            } else {
                // balFactor(ass->right) == -1 do RL
                node *p = ass, *q = p->right, *r = q->left, *rl = r->left, *rr = r->right, *mum = ass->mum;
                r->left = p;
                r->right = q;
                p->right = rl;
                q->left = rr;
                p->mum = r;
                q->mum = r;
                r->mum = mum;
                if (rl != nullptr) {
                    rl->mum = p;
                }
                if (rr != nullptr) {
                    rr->mum = q;
                }
                r->height = resolveHeight(r);
                p->height = resolveHeight(p);
                q->height = resolveHeight(q);
                if (mum != nullptr) {
                    if (mum->left == p) {
                        mum->left = r;
                    } else {
                        mum->right = r;
                    }
                }
                ass = r;
            }
        }
        int res = resolveHeight(ass);
        if (res != ass->height){
            changed = true;
            ass->height = res;
        }
    } while (changed && ass->mum != nullptr);
    if (ass->mum == nullptr){
        return ass;
    } else {
        return nullptr;
    }
}

node* MainWindow::insToTree(node* head, int insval){
    node* ass = insert(head, insval);
    node* newHead = calHeight(ass);
    if (newHead != nullptr){
        return newHead;
    }
    return head;
}

node* MainWindow::insert(node* head, int insval){
    node* traverse = head;
    if (insval < traverse->val){
        if (traverse->left == nullptr){
            //create node at left
            node* newNode = new node;
            newNode->mum = head;
            newNode->val = insval;
            head->left = newNode;
            return newNode;
        }
        return insert(traverse->left, insval);
    } else {
        if (traverse->right == nullptr){
            //create node at left
            node* newNode = new node;
            newNode->mum = head;
            newNode->val = insval;
            head->right = newNode;
            return newNode;
        }
        return insert(traverse->right, insval);
    }
}

void MainWindow::paintEvent(QPaintEvent *event){
    pair<int, int> currentCoord = make_pair(500, 100); // x, y
    int baseline = 100;
    if (head != nullptr){
        drawTreeRecur(head, currentCoord, baseline, 0);
    }
}

void MainWindow::drawTreeRecur(node* target, pair<int, int> currentCoord, int baseline, int height){
    int gap = calWidth(baseline, height);
    if (target->left != nullptr){
        QPainter painter(this);
        painter.drawLine(currentCoord.first, currentCoord.second, currentCoord.first - gap, currentCoord.second + 25);
        drawTreeRecur(target->left, make_pair(currentCoord.first - gap, currentCoord.second + 25), baseline, height + 1);
    }
    //paint tree
    QPainter painter(this);
    painter.drawText(currentCoord.first, currentCoord.second, QString::fromStdString(to_string(target->val)));
    if (target->right != nullptr){
        QPainter painter(this);
        painter.drawLine(currentCoord.first, currentCoord.second, currentCoord.first + gap, currentCoord.second + 25);
        drawTreeRecur(target->right, make_pair(currentCoord.first + gap, currentCoord.second + 25), baseline, height + 1);
    }
}

int MainWindow::calWidth(int num, int height){
    for (int i = 0; i < height; i++){
        num = num / 2;
    }
    return num;
}

void MainWindow::run(){
    QLineEdit *data = findChild<QLineEdit*>("Input");
    string input = data->text().toStdString();
    vector<string> inputs = split(input, ',');
    vector<int> inputNum;
    for (auto str : inputs){
        inputNum.push_back(stoi(str));
    }
    head = new node{nullptr, nullptr, nullptr, inputNum[0], -1};
    for (int i = 1; i < inputNum.size(); i++){
        head = insToTree(head, inputNum[i]);
        delay(1000);
        update();

    }
}


