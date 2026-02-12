#include "mainwindow.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QSignalBlocker>
#include <QDoubleValidator>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("Converter");
    resize(500, 200);

    tabWidget = new QTabWidget(this);

    // Length
    tabWidget->addTab(
        createTab(
            {"m", "km", "in", "ft", "mi"},
            "editTopLength", "comboTopLength",
            "editBottomLength", "comboBottomLength"
            ),
        "Length"
        );

    // Mass
    tabWidget->addTab(
        createTab(
            {"kg", "lb", "oz"},
            "editTopMass", "comboTopMass",
            "editBottomMass", "comboBottomMass"
            ),
        "Mass"
        );

    // Temperature
    tabWidget->addTab(
        createTab(
            {"C", "F", "K"},
            "editTopTemp", "comboTopTemp",
            "editBottomTemp", "comboBottomTemp"
            ),
        "Temperature"
        );

    connect(tabWidget, &QTabWidget::currentChanged,
            this, &MainWindow::recalculateCurrent);

    setCentralWidget(tabWidget);
}

QWidget* MainWindow::createTab(const QStringList& units,
                               const QString& topEditName,
                               const QString& topComboName,
                               const QString& bottomEditName,
                               const QString& bottomComboName)
{
    QWidget* tab = new QWidget;
    auto* mainLayout = new QVBoxLayout(tab);

    // Верхній рядок
    auto* topLayout = new QHBoxLayout;
    QLineEdit* editTop = new QLineEdit;
    QComboBox* comboTop = new QComboBox;

    editTop->setObjectName(topEditName);
    comboTop->setObjectName(topComboName);
    comboTop->addItems(units);

    editTop->setValidator(new QDoubleValidator(this));

    topLayout->addWidget(editTop);
    topLayout->addWidget(comboTop);

    // Нижній рядок
    auto* bottomLayout = new QHBoxLayout;
    QLineEdit* editBottom = new QLineEdit;
    QComboBox* comboBottom = new QComboBox;

    editBottom->setObjectName(bottomEditName);
    comboBottom->setObjectName(bottomComboName);
    comboBottom->addItems(units);

    editBottom->setValidator(new QDoubleValidator(this));

    bottomLayout->addWidget(editBottom);
    bottomLayout->addWidget(comboBottom);

    mainLayout->addLayout(topLayout);
    mainLayout->addLayout(bottomLayout);
    mainLayout->addStretch();

    // 🔹 Підключення сигналів
    connect(editTop, &QLineEdit::textEdited,
            this, &MainWindow::recalculateFromTop);

    connect(editBottom, &QLineEdit::textEdited,
            this, &MainWindow::recalculateFromBottom);

    connect(comboTop, &QComboBox::currentIndexChanged,
            this, &MainWindow::recalculateCurrent);

    connect(comboBottom, &QComboBox::currentIndexChanged,
            this, &MainWindow::recalculateCurrent);

    return tab;
}

Converter::Mode MainWindow::currentMode() const
{
    int index = tabWidget->currentIndex();

    if (index == 0) return Converter::Mode::Length;
    if (index == 1) return Converter::Mode::Mass;

    return Converter::Mode::Temperature;
}

QLineEdit* MainWindow::currentTopEdit() const
{
    return tabWidget->currentWidget()->findChildren<QLineEdit*>()[0];
}

QLineEdit* MainWindow::currentBottomEdit() const
{
    return tabWidget->currentWidget()->findChildren<QLineEdit*>()[1];
}

QComboBox* MainWindow::currentTopCombo() const
{
    return tabWidget->currentWidget()->findChildren<QComboBox*>()[0];
}

QComboBox* MainWindow::currentBottomCombo() const
{
    return tabWidget->currentWidget()->findChildren<QComboBox*>()[1];
}

void MainWindow::recalculateFromTop()
{
    QLineEdit* top = currentTopEdit();
    QLineEdit* bottom = currentBottomEdit();
    QComboBox* topUnit = currentTopCombo();
    QComboBox* bottomUnit = currentBottomCombo();

    bool ok = false;
    double value = top->text().trimmed().toDouble(&ok);

    if (!ok) {
        markInvalid(top);
        return;
    }

    clearInvalid(top);

    double result = Converter::convert(
        value,
        currentMode(),
        topUnit->currentText(),
        bottomUnit->currentText()
        );

    QSignalBlocker blocker(bottom);
    bottom->setText(formatNumber(result));
}

void MainWindow::recalculateFromBottom()
{
    QLineEdit* top = currentTopEdit();
    QLineEdit* bottom = currentBottomEdit();
    QComboBox* topUnit = currentTopCombo();
    QComboBox* bottomUnit = currentBottomCombo();

    bool ok = false;
    double value = bottom->text().trimmed().toDouble(&ok);

    if (!ok) {
        markInvalid(bottom);
        return;
    }

    clearInvalid(bottom);

    double result = Converter::convert(
        value,
        currentMode(),
        bottomUnit->currentText(),
        topUnit->currentText()
        );

    QSignalBlocker blocker(top);
    top->setText(formatNumber(result));
}

void MainWindow::recalculateCurrent()
{
    recalculateFromTop();
}

QString MainWindow::formatNumber(double value) const
{
    return QString::number(value, 'g', 10);
}

void MainWindow::markInvalid(QLineEdit* edit)
{
    edit->setStyleSheet("border: 1px solid red;");
}

void MainWindow::clearInvalid(QLineEdit* edit)
{
    edit->setStyleSheet("");
}
