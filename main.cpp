#include "mainwindow.h"
#include <QApplication>
#include <QVBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QPushButton>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;
    w.resize(400, 500);

    QWidget* centralWidget = new QWidget(&w);
    centralWidget->setStyleSheet("border: 1px solid green");
    w.setCentralWidget(centralWidget);

    QVBoxLayout* vl = new QVBoxLayout(centralWidget);

    QLabel* display = new QLabel("", centralWidget);
    display->setFixedHeight(50);
    display->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    display->setStyleSheet("border: 2px solid red; font-size: 20px;");
    vl->addWidget(display);

    QWidget* gridContainer = new QWidget(centralWidget);
    QGridLayout* gl = new QGridLayout(gridContainer);

    double firstNumber = 0;
    QString operation = "";

    auto setOperation = [&](const QString& op){
        firstNumber = display->text().toDouble();
        operation = op;
        display->clear();
    };

    for(int i = 0; i < 10; ++i) {
        QPushButton* btn = new QPushButton(QString::number(i), gridContainer);
        btn->setFixedHeight(50);
        int row = (9 - i) / 3;
        int col = (i == 0) ? 1 : (i - 1) % 3;
        gl->addWidget(btn, row, col);
        QObject::connect(btn, &QPushButton::clicked, [i, display](){
            display->setText(display->text() + QString::number(i));
        });
    }

    QPushButton* bAdd = new QPushButton("+", gridContainer);
    QPushButton* bSub = new QPushButton("-", gridContainer);
    QPushButton* bMult = new QPushButton("*", gridContainer);
    QPushButton* bDiv = new QPushButton("/", gridContainer);
    QPushButton* bEnter = new QPushButton("ENTER", gridContainer);

    bAdd->setFixedHeight(50);
    bSub->setFixedHeight(50);
    bMult->setFixedHeight(50);
    bDiv->setFixedHeight(50);
    bEnter->setFixedHeight(50);

    gl->addWidget(bAdd, 0, 3);
    gl->addWidget(bSub, 1, 3);
    gl->addWidget(bMult, 2, 3);
    gl->addWidget(bDiv, 3, 3);
    gl->addWidget(bEnter, 3, 2);

    QObject::connect(bAdd, &QPushButton::clicked, [=,&setOperation](){ setOperation("+"); });
    QObject::connect(bSub, &QPushButton::clicked, [=,&setOperation](){ setOperation("-"); });
    QObject::connect(bMult, &QPushButton::clicked, [=,&setOperation](){ setOperation("*"); });
    QObject::connect(bDiv, &QPushButton::clicked, [=,&setOperation](){ setOperation("/"); });

    QObject::connect(bEnter, &QPushButton::clicked, [=,&firstNumber,&operation](){
        double secondNumber = display->text().toDouble();
        double result = 0;
        if(operation == "+") result = firstNumber + secondNumber;
        else if(operation == "-") result = firstNumber - secondNumber;
        else if(operation == "*") result = firstNumber * secondNumber;
        else if(operation == "/") result = (secondNumber != 0 ? firstNumber / secondNumber : 0);
        display->setText(QString::number(result));
        firstNumber = result;
        operation = "";
    });

    vl->addWidget(gridContainer);
    w.show();
    return a.exec();
}
