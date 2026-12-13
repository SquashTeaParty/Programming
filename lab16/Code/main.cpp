#include "mainwindow.h"

#include <QApplication>
#include <QLoggingCategory>

int main(int argc, char *argv[])
{
    QLoggingCategory::setFilterRules("default.debug=true");

    QApplication a(argc, argv);
    MainWindow w;
    w.show();
    return QApplication::exec();
}
