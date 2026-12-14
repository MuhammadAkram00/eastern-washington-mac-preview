#include "game_window.h"
#include <QApplication>
#include <QPalette>
#include <QStyleFactory>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    app.setApplicationName("Eastern Washington");
    app.setApplicationVersion("2.0.0");
    app.setOrganizationName("MuhammadAkram00");
    app.setStyle(QStyleFactory::create("Fusion"));
    QPalette palette(QColor("#f3e9cd"));
    palette.setColor(QPalette::WindowText, QColor("#263b2e"));
    palette.setColor(QPalette::Text, QColor("#263b2e"));
    palette.setColor(QPalette::Base, QColor("#fff8e8"));
    app.setPalette(palette);
    GameWindow window;
    window.show();
    return app.exec();
}
