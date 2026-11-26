#include "ui/MainWindow.h"

#include <QApplication>
#include <QFile>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setApplicationName("GameVault Store");
    app.setApplicationVersion("1.1.0");
    app.setOrganizationName("Saifullah Naeem");

    QFile styleFile(":/assets/styles/theme.qss");
    if (styleFile.open(QFile::ReadOnly)) {
        app.setStyleSheet(QLatin1String(styleFile.readAll()));
        styleFile.close();
    }

    MainWindow window;
    window.show();
    return app.exec();
}
