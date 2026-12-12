#include "mainwindow.h"
#include <QApplication>
#include <QFile>
#include <QDebug>
#include <QDir>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    QFile styleFile("style.qss");
    if (styleFile.open(QFile::ReadOnly | QFile::Text)) {
        app.setStyleSheet(styleFile.readAll());
        qDebug() << "SUCCESS: style.qss loaded successfully!";
        styleFile.close();
    } else {
        qDebug() << "ERROR: Could not find style.qss!";
        qDebug() << "Looked in:" << QDir::currentPath(); // Покажет, где именно ищет программа
    }

    MainWindow mainWindow;
    mainWindow.showMaximized();
    return app.exec();
}