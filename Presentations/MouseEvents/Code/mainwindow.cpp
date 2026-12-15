#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setFixedSize(600, 600);

    MyWidget *mw = new MyWidget(this);
    mw->setGeometry(50, 50, 500, 500);
    mw->setFocus();
}

MainWindow::~MainWindow()
{
    delete ui;
}

MyWidget::MyWidget(QWidget *parent)
    : QWidget(parent)
    , background(":/img.png")
{
    text = "Мне было лень делать\nвзаимодействия с бомжом";
    setFocusPolicy(Qt::StrongFocus);
}

void MyWidget::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);

    QPainter painter(this);

    if (!background.isNull()) {
        painter.drawPixmap(rect(), background);
    } else {                                            // if Vasiliy isn't there
        painter.setBrush(Qt::blue);
        painter.drawRect(rect());
    }

    painter.setPen(Qt::black);
    QFont font = painter.font();
    font.setPointSize(12);
    painter.setFont(font);
    painter.drawText(rect(), Qt::AlignHCenter | Qt::AlignTop, text);
}

void MyWidget::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        dumpEvent(event, "нажата левая кнопка");
    } else if (event->button() == Qt::RightButton) {
        dumpEvent(event, "нажата правая кнопка");
    }
}

void MyWidget::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        dumpEvent(event, "Левая кнопка отпущена");
    } else if (event->button() == Qt::RightButton) {
        dumpEvent(event, "Правая кнопка отпущена");
    }
}

void MyWidget::mouseMoveEvent(QMouseEvent *event)
{
    dumpEvent(event, "Мышь перемещается при зажатой кнопке");
}

void MyWidget::enterEvent(QEnterEvent *event)
{
    Q_UNUSED(event);
    text = "Курсор вошел в область виджета";
    update();
}

void MyWidget::leaveEvent(QEvent *event)
{
    Q_UNUSED(event);
    text = "Курсор покинул область виджета";
    update();
}

void MyWidget::mouseDoubleClickEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        dumpEvent(event, "Двойное нажатие левой кнопки");
    }
}

void MyWidget::dumpEvent(QMouseEvent *event, const QString &strMsg)
{
    const QPoint pos = event->position().toPoint();
    const QPoint globalPos = event->globalPosition().toPoint();

    text = "Событие: " + strMsg;
    text += "\n x(MyWidget)= " + QString::number(pos.x())
            + "\n y(MyWidget)= " + QString::number(pos.y());
    text += "\n x(Screen)= " + QString::number(globalPos.x())
            + "\n y(Screen)= " + QString::number(globalPos.y());
    update();
}

void MyWidget::wheelEvent(QWheelEvent *event)
{
    int delta = event->angleDelta().y();
    QSize currentSize = this->size();

    if (delta > 0) {
        currentSize += QSize(20, 20);
        text = "Увеличение размера";
    } else {
        currentSize -= QSize(20, 20);
        text = "Уменьшение размера";
    }

    this->resize(
        currentSize.width() < minimumWidth() ? minimumWidth() : currentSize.width(),
        currentSize.height() < minimumHeight() ? minimumHeight() : currentSize.height()
        );
    update();
}
