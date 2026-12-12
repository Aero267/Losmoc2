#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "visualisation\\userPanelsHeaderFiles\\logPanel.h"
#include "visualisation\\userPanelsHeaderFiles\\graphicPanel.h"
#include "visualisation\\userPanelsHeaderFiles\\leftToolBar.h"
#include "visualisation\\userPanelsHeaderFiles\\upToolBar.h"
#include "visualisation\\userPanelsHeaderFiles\\menuPanel.h"
#include "visualisation\\userPanelsHeaderFiles\\settingsPanel.h"
#include "visualisation\\userPanelsHeaderFiles\\itemsPanel.h"

#include <QMainWindow>
#include <QApplication>

class Mesh;

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private:
    Ui::MainWindow *ui;

    MenuPanel *menu;
    UpToolBar *upToolBar;
    LeftToolBar *leftToolBar;

    QWidget *mainContainer;
    QWidget *leftWindow;
    QWidget *centralWindow;
    QWidget *rightWindow;
    GraphicPanel *graphicPanel;

    Mesh *globalMesh;

    SettingsPanel *settings;
    ItemsPanel *itemsPanel;

    // Создание
    void createMenu();
    void createToolBars();
    void createCentralWidget();
    void createLeftPanel();
    void createCentralPanel();
    void createRightPanel();
    void setupConnections();

private slots:
    void onBuildMesh();
    void onExportMesh();
};

#endif // MAINWINDOW_H