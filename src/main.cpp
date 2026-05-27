#include <QApplication>
#include <QStyle>
#include <QFont>
#include "browserwindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setApplicationName("Moment");
    app.setOrganizationName("Moment");
    app.setApplicationVersion("1.0");

    app.setStyle("Fusion");

    BrowserWindow window;
    window.resize(1280, 800);
    window.show();

    return app.exec();
}
