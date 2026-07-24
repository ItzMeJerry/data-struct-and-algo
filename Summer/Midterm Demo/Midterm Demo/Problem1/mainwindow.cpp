#include "mainwindow.h"
#include "ui_mainwindow.h"
using namespace std;

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    connect(ui->Calculate, &QPushButton::clicked, this, &MainWindow::computation);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void List::remove(vector<char> keep){
    vector<tuple<char, int, int>> res;
    for (auto singleKeep : keep){
        bool found = false;
        int i;
        for (i = 0; i < list.size(); i++){
            if (singleKeep == get<0>(list[i])){
                found = true;
                break;
            }
        }
        if (found){
            res.push_back(list[i]);
        }
    }
    list = res;
}

string MainWindow::ueslessstring(map<char, int> e){
    string returnstring;
    for (auto mapelement : e){
        returnstring += string(1, mapelement.first) + ' ' + to_string(mapelement.second) + "cup/cups ";
    }
    return returnstring;
}

List MainWindow::initList(){
    List l;
    l.list.push_back(make_tuple('A', 33, 343));
    l.list.push_back(make_tuple('B', 20, 366));
    l.list.push_back(make_tuple('C', 36, 366));
    l.list.push_back(make_tuple('D', 55, 520));
    l.list.push_back(make_tuple('E', 63, 534));
    l.list.push_back(make_tuple('F', 32, 302));
    l.list.push_back(make_tuple('G', 58, 534));
    l.list.push_back(make_tuple('H', 55, 268));
    l.list.push_back(make_tuple('I', 60, 560));
    l.list.push_back(make_tuple('J', 63, 600));
    return l;
    //return List({make_tuple('A', 33, 343), make_tuple('B', 20, 366), make_tuple('C', 36, 366), make_tuple('D', 55, 520), make_tuple('E', 63, 534), make_tuple('F', 32, 302), make_tuple('G', 58, 534), make_tuple('H', 55, 268), make_tuple('I', 60, 560), make_tuple('J', 63, 600)});
}

void MainWindow::computation(){
    stringstream output;
    int inputcal = stoi(ui->Cal->text().toStdString());
    //cin >> inputcal;
    vector<int> curcost(inputcal + 1);
    vector<char> lastdigit(inputcal + 1);
    List l = initList();
    string keepInput;
    stringstream keep;
    //cin >> keepInput;
    string str = ui->Names->text().toStdString();
    keep << str;
    vector<char> KeepList;
    char keepChar, wasteChar;
    while (true){
        keep >> keepChar;
        KeepList.push_back(keepChar);
        if (!(keep >> wasteChar)){
            break;
        }
    }
    l.remove(KeepList);
    vector<char> onlyConsider;
    //    l.sortList();
    for (const auto &singleList : l.list){
        char item = get<0>(singleList);
        int price = get<1>(singleList);
        int cal = get<2>(singleList);
        for (int i = 1; i <= inputcal; i++){
            int newcost = i - cal >= 0? curcost[i - cal] + price : 0;
            if (newcost > curcost[i]){
                curcost[i] = newcost;
                lastdigit[i] = item;
            }
        }
        onlyConsider.push_back(item);
        //cout << curcost[inputcal] << ' ';
        output << "Only consider ";
        for (int i = 0; i < onlyConsider.size(); i++){
            if (i == 0){
                output << onlyConsider[i];
                continue;
            }
            output << ',' << onlyConsider[i];
        }
        output << ": ";
        for (int calscope = inputcal; calscope > 0;){
            if (lastdigit[calscope] != '\0'){
                output << lastdigit[calscope] << ' ';
            } else {
                break;
            }
            for (auto single : l.list){
                if (lastdigit[calscope] == get<0>(single)){
                    calscope -= get<2>(single);
                    break;
                }
            }
        }
        output << '\n';
    }
    map<char, int> accum;
    for (int calscope = inputcal; calscope > 0;){
        if (lastdigit[calscope] != '\0'){
            //output << lastdigit[calscope] << ' ';
            accum[lastdigit[calscope]]++;
        } else {
            break;
        }
        for (auto single : l.list){
            if (lastdigit[calscope] == get<0>(single)){
                calscope -= get<2>(single);
                break;
            }
        }
    }
    output << "When upper limit of calories is " << inputcal << ", bought " << ueslessstring(accum) << "spent " << curcost[inputcal] << " coins";
    screenOutput = output.str();
}

void MainWindow::paintEvent(QPaintEvent* event){
    ui->output->setText(QString::fromStdString(screenOutput));
}
