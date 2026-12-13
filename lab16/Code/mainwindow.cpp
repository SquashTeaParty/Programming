#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QButtonGroup>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    connect(ui->SwapTexts, &QToolButton::clicked, this, &MainWindow::onSwapTextsClicked);

    QButtonGroup *checkGroup = new QButtonGroup(this);
    checkGroup->setExclusive(false);

    checkGroup->addButton(ui->check1, 1);
    checkGroup->addButton(ui->check2, 2);
    checkGroup->addButton(ui->check3, 3);

    connect(checkGroup, &QButtonGroup::idToggled, this, &MainWindow::onCheckBox);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::onSwapTextsClicked()
{
    QTextEdit*      leftText    = ui->swap1;
    QTextEdit*      rightText   = ui->swap2;
    QToolButton*    swapButton  = ui->SwapTexts;

    if(swapButton->text() == "->") {
        swapButton->setText("<-");
    } else {
        swapButton->setText("->");
    }

    QString tmp = leftText->toPlainText();
    leftText->setPlainText(rightText->toPlainText());
    rightText->setPlainText(tmp);
}

void MainWindow::onCheckBox(int id, bool checked)
{
    switch(id) {
    case 1:
        ui->checkable1->setVisible(checked);
        break;
    case 2:
        ui->checkable2->setVisible(checked);
        break;
    case 3:
        ui->checkable3->setVisible(checked);
        break;
    }
}
