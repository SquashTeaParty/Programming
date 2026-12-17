#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QButtonGroup>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void onDigitClicked(int id);
    void onOperatorClicked(int id);
    void onActionClicked(int id);

private:
    Ui::MainWindow *ui;
    QButtonGroup *digitGroup;
    QButtonGroup *operatorGroup;
    QButtonGroup *actionGroup;

    QString currentInput = "0";
    double firstOperand = 0.0;
    int currentOperator = 0;
};
#endif // MAINWINDOW_H
