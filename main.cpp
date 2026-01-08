#include <QApplication>
#include <QSplashScreen>
#include <QTimer>
#include "CalculatorWindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QPixmap pixmap("splash.png");
    QSplashScreen splash(pixmap);
    splash.show();
    app.processEvents();

    QTimer::singleShot(3000, &splash, &QSplashScreen::close);

    CalculatorWindow window;
    window.show();

    return app.exec();
}
