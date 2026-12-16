#ifndef MENUPANEL_H
#define MENUPANEL_H

#include <QMenuBar>
#include <QMenu>
#include <QAction>

class MenuPanel: public QMenuBar{
    Q_OBJECT
public:
    MenuPanel(QWidget *parent = nullptr);

protected slots:
    void onQuitActionClicked();

signals:
    void quitActionTriggered();
    void saveActionTriggered();
    void openActionTriggered();
    void newActionTriggered();

private:
    QMenu *fileMenu;
    QMenu *helpMenu;
    QAction *quitAction;
    QAction *aboutAction;
    QAction *saveAction;
    QAction *cancelAction;
    QAction *openAction;
    QAction *newAction;
    QAction *aboutQtAction;

    QPixmap *newIcon = new QPixmap("icons\\new.png");
    QPixmap *closeIcon = new QPixmap("icons\\close.png");
    QPixmap *openIcon = new QPixmap("icons\\open.png");
    QPixmap *saveIcon = new QPixmap("icons\\save.png");

    void setupUI();
};

#endif // MENUPANEL_H