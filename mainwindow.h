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
#include <QString>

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

    QString currentSection = "Geometry";

    void createToolBars();
    void createMenu();
    void createCentralWidget();
    void createLeftPanel();
    void createCentralPanel();
    void createRightPanel();
    void setupConnections();

    void saveProject(const QString &fileName);
    void loadProject(const QString &fileName);

private slots:
    void onBuildMesh();
    void onExportMesh();
    void onSaveProject();
    void onOpenProject();
    void onNewProject();
};

#endif // MAINWINDOW_H