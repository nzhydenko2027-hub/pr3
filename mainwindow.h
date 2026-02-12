#pragma once

#include <QMainWindow>
#include <QTabWidget>
#include <QLineEdit>
#include <QComboBox>
#include "converter.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);

private slots:
    void recalculateFromTop();
    void recalculateFromBottom();
    void recalculateCurrent();

private:
    QWidget* createTab(const QStringList& units,
                       const QString& topEditName,
                       const QString& topComboName,
                       const QString& bottomEditName,
                       const QString& bottomComboName);

    Converter::Mode currentMode() const;
    QString formatNumber(double value) const;
    void markInvalid(QLineEdit* edit);
    void clearInvalid(QLineEdit* edit);

    QLineEdit* currentTopEdit() const;
    QLineEdit* currentBottomEdit() const;
    QComboBox* currentTopCombo() const;
    QComboBox* currentBottomCombo() const;

    QTabWidget* tabWidget;
};
