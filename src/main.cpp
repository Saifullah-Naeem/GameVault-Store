#include "mainwindow.h"
#include <QApplication>
#include <QFile>
#include <QIcon>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    a.setApplicationName("GameVault Store");
    a.setApplicationVersion("1.0.0");
    a.setOrganizationName("Saifullah Naeem");

    // Load Steam-inspired dark theme
    QFile styleFile(":/assets/styles/theme.qss");
    if (styleFile.open(QFile::ReadOnly)) {
        a.setStyleSheet(QLatin1String(styleFile.readAll()));
        styleFile.close();
    }

    MainWindow w;
    w.setWindowTitle("GameVault Store");
    w.show();
    return a.exec();
}
