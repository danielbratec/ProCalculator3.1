#ifndef CALCULATORWINDOW_H
#define CALCULATORWINDOW_H

#include <QMainWindow>
#include <QLineEdit>
#include <QPushButton>
#include <QGridLayout>
#include <QVBoxLayout>
#include <gsl/gsl_statistics.h>
#include <cmath>

class CalculatorWindow : public QMainWindow {
    Q_OBJECT

public:
    CalculatorWindow(QWidget *parent = nullptr);
    ~CalculatorWindow();

private slots:
    void onButtonClicked();
    void onCalculate();

private:
    QLineEdit *inputDisplay;
    QLineEdit *resultDisplay;
    void createButtons(QGridLayout *layout);
    QString currentInput;

    
    double calculateMath(const QString &expr);
    double calculateStats(const std::vector<double> &data, const QString &func);
    double calculateScience(const QString &expr);
};

#endif