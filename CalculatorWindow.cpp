#include "CalculatorWindow.h"
#include <QDebug>
#include <QStringList>
#include <vector>
#include <QProcess>
#include <gsl/gsl_statistics.h>
#include <cmath>

CalculatorWindow::CalculatorWindow(QWidget *parent)
    : QMainWindow(parent), currentInput("") {
    setWindowTitle("Math, Stats & Science Calculator");
    resize(400, 500);

    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);

    inputDisplay = new QLineEdit(this);
    inputDisplay->setPlaceholderText("Enter expression, e.g., 'sin(45)' or 'stats mean 1,2,3'");
    mainLayout->addWidget(inputDisplay);

    resultDisplay = new QLineEdit(this);
    resultDisplay->setReadOnly(true);
    mainLayout->addWidget(resultDisplay);

    QGridLayout *buttonLayout = new QGridLayout();
    createButtons(buttonLayout);
    mainLayout->addLayout(buttonLayout);

    QPushButton *calcButton = new QPushButton("Calculate", this);
    connect(calcButton, &QPushButton::clicked, this, &CalculatorWindow::onCalculate);
    mainLayout->addWidget(calcButton);
}

CalculatorWindow::~CalculatorWindow() {}

void CalculatorWindow::createButtons(QGridLayout *layout) {
    QStringList buttons = {
        "7", "8", "9", "/",
        "4", "5", "6", "*",
        "1", "2", "3", "-",
        "0", ".", "=", "+",
        "sin", "cos", "tan", "log",
        "exp", "sqrt", "pow", "stats"
    };

    int row = 0, col = 0;
    for (const auto &text : buttons) {
        QPushButton *button = new QPushButton(text, this);
        connect(button, &QPushButton::clicked, this, &CalculatorWindow::onButtonClicked);
        layout->addWidget(button, row, col);
        col++;
        if (col > 3) { col = 0; row++; }
    }
}

void CalculatorWindow::onButtonClicked() {
    QPushButton *button = qobject_cast<QPushButton*>(sender());
    if (button) {
        currentInput += button->text();
        inputDisplay->setText(currentInput);
    }
}

void CalculatorWindow::onCalculate() {
    QString expr = inputDisplay->text().trimmed();
    double result = 0.0;

    if (expr.startsWith("stats")) {
        QStringList parts = expr.split(" ", Qt::SkipEmptyParts);
        if (parts.size() >= 3) {
            QString func = parts[1];
            std::vector<double> data;
            for (int i = 2; i < parts.size(); ++i) {
                data.push_back(parts[i].toDouble());
            }
            result = calculateStats(data, func);
        }
    } else if (expr.contains("sin") || expr.contains("cos") || expr.contains("tan") ||
               expr.contains("log") || expr.contains("exp") || expr.contains("sqrt") || expr.contains("pow")) {
        result = calculateScience(expr);
    } else {
        result = calculateMath(expr);
    }

    resultDisplay->setText(QString::number(result));
    currentInput = "";
}

double CalculatorWindow::calculateMath(const QString &expr) {
    QProcess process;
    process.start("python3", QStringList() << "-c" << "print(eval('" + expr + "'))");
    process.waitForFinished();
    return process.readAllStandardOutput().toDouble();
}

double CalculatorWindow::calculateStats(const std::vector<double> &data, const QString &func) {
    if (data.empty()) return 0.0;
    double *gsl_data = new double[data.size()];
    std::copy(data.begin(), data.end(), gsl_data);

    double result = 0.0;
    if (func == "mean") {
        result = gsl_stats_mean(gsl_data, 1, data.size());
    } else if (func == "median") {
        result = gsl_stats_median(gsl_data, 1, data.size());
    } else if (func == "stddev") {
        result = gsl_stats_sd(gsl_data, 1, data.size());
    }

    delete[] gsl_data;
    return result;
}

double CalculatorWindow::calculateScience(const QString &expr) {
    if (expr.startsWith("sin(")) {
        double val = expr.mid(4, expr.size() - 5).toDouble();
        return sin(val * M_PI / 180);
    } else if (expr.startsWith("cos(")) {
        double val = expr.mid(4, expr.size() - 5).toDouble();
        return cos(val * M_PI / 180);
    } else if (expr.startsWith("tan(")) {
        double val = expr.mid(4, expr.size() - 5).toDouble();
        return tan(val * M_PI / 180);
    } else if (expr.startsWith("log(")) {
        double val = expr.mid(4, expr.size() - 5).toDouble();
        return log10(val);
    } else if (expr.startsWith("exp(")) {
        double val = expr.mid(4, expr.size() - 5).toDouble();
        return exp(val);
    } else if (expr.startsWith("sqrt(")) {
        double val = expr.mid(5, expr.size() - 6).toDouble();
        return sqrt(val);
    } else if (expr.startsWith("pow(")) {
        QStringList parts = expr.mid(4, expr.size() - 5).split(",");
        if (parts.size() == 2) {
            return pow(parts[0].toDouble(), parts[1].toDouble());
        }
    }
    return 0.0;
}
