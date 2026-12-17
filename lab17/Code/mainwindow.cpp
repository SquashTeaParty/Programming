#include "mainwindow.h"
#include "ui_mainwindow.h"


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    digitGroup = new QButtonGroup(this);
    for (int i = 0; i < 10; ++i) {
        auto *btn = findChild<QPushButton *>(QString("but_%1").arg(i));
        if (btn) {
            digitGroup->addButton(btn, i);
        }
    }
    connect(digitGroup, &QButtonGroup::idClicked,
            this, &MainWindow::onDigitClicked);

    operatorGroup = new QButtonGroup(this);
    operatorGroup->addButton(ui->but_equal, 0);
    operatorGroup->addButton(ui->but_plus, 1);
    operatorGroup->addButton(ui->but_minus, 2);
    operatorGroup->addButton(ui->but_multiply, 3);
    operatorGroup->addButton(ui->but_divide, 4);
    connect(operatorGroup, &QButtonGroup::idClicked,
            this, &MainWindow::onOperatorClicked);

    actionGroup = new QButtonGroup(this);
    actionGroup->addButton(ui->but_Clear, 0);
    actionGroup->addButton(ui->but_Back, 1);
    actionGroup->addButton(ui->but_Inverse, 2);
    actionGroup->addButton(ui->but_frac, 3);
    actionGroup->addButton(ui->but_percent, 4);
    connect(actionGroup, &QButtonGroup::idClicked,
            this, &MainWindow::onActionClicked);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::onDigitClicked(int id)
{
    if (currentInput == "0") {
        currentInput = QString::number(id);
    } else if (currentInput == "-0") {
        currentInput = "-" + QString::number(id);
    } else {
        currentInput += QString::number(id);
    }

    ui->sc_input->display(currentInput);
}

void MainWindow::onOperatorClicked(int id)
{
    if (id == 0) {
        if (currentOperator == 0) {
            return;
        }

        double secondOperator = currentInput.toDouble();
        double result = 0.0;

        switch (currentOperator) {
        case 1: result = firstOperand + secondOperator; break;
        case 2: result = firstOperand - secondOperator; break;
        case 3: result = firstOperand * secondOperator; break;
        case 4:
            if (qFuzzyIsNull(secondOperator)) {
                ui->sc_output->display("Err");
                ui->sc_input->display(0);
                ui->sc_operator->setText("");
                currentInput = "0";
                firstOperand = 0.0;
                currentOperator = 0;
                return;
            }
            result = firstOperand / secondOperator;
            break;
        }

        firstOperand = result;
        ui->sc_output->display(QString::number(result, 'g', 10));
        ui->sc_operator->setText("=");

        currentInput = "0";
        ui->sc_input->display(currentInput);
        currentOperator = 0;
        return;
    }

    if (currentInput != "0") {
        firstOperand = currentInput.toDouble();
        ui->sc_output->display(currentInput);
        currentInput = "0";
        ui->sc_input->display(currentInput);
    } else {
        ui->sc_output->display(QString::number(firstOperand, 'g', 10));
    }

    currentOperator = id;

    switch (id) {
    case 1: ui->sc_operator->setText("+"); break;
    case 2: ui->sc_operator->setText("-"); break;
    case 3: ui->sc_operator->setText("*"); break;
    case 4: ui->sc_operator->setText("/"); break;
    }
}

void MainWindow::onActionClicked(int id)
{
    switch (id) {
    case 0: // Clear
        if (currentInput != "0") {
            currentInput = "0";
            ui->sc_input->display(0);
        } else {
            currentInput = "0";
            firstOperand = 0.0;
            currentOperator = 0;
            ui->sc_input->display(0);
            ui->sc_output->display(0);
            ui->sc_operator->setText("");
        }
        break;

    case 1: // Back
        currentInput.chop(1);
        if (currentInput.isEmpty() || currentInput == "-") {
            currentInput = "0";
        }
        ui->sc_input->display(currentInput);
        break;

    case 2: // Inverse
        if (currentInput != "0") {
            if (currentInput.startsWith('-')) {
                currentInput.remove(0, 1);
            } else {
                currentInput.prepend('-');
            }
            ui->sc_input->display(currentInput);
        }
        break;

    case 3: // Frac
        if (!currentInput.contains('.')) {
            currentInput += '.';
            ui->sc_input->display(currentInput);
        }
        break;

    case 4: { // Percent
        double val = currentInput.toDouble() / 100.0;
        currentInput = QString::number(val, 'g', 10);
        ui->sc_input->display(currentInput);
        break;
    }
    }
}
