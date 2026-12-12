#ifndef ITEMSPANEL_H
#define ITEMSPANEL_H

#include "..\\userWidgetsHeaderFiles\\losmocListWidget.h"
#include "..\\..\\logic\\geometryModule\\header\\primitive.h"

#include <QWidget>
#include <QPoint>

class ItemsPanel: public QWidget{
    Q_OBJECT
public:
    ItemsPanel(QWidget *parent = nullptr);

    QList<Primitive*> getAllPrimitives() const { return geometryItemsList; }
    ~ItemsPanel() override;

signals:
    void primitiveIsChecked(Primitive *primitive);
    void primitivesChanged();       // для авто-пересборки графики
    void noPrimitiveSelected();     // для очистки панели настроек
    void listSelectionChanged(const QList<Primitive*> &selectedPrimitives);

public slots:
    void addPrimitive(const QString &text, const QIcon &icon);
    void itemIsChecked(QListWidgetItem *current, QListWidgetItem *previous);
    void changePrimitiveName(QListWidgetItem *item);
    void updateListWidget();
    void deletePrimitive(QListWidgetItem *item);
    void deleteSelectedPrimitive();
    void performSubtractOperation();
    void selectPrimitives(const QList<Primitive*> &primitives);
    void setActiveSection(const QString &section);

private slots:
    void showContextMenu(const QPoint &pos);
    void onListSelectionChanged();

private:
    QListWidget *itemsListWidget;
    QList<Primitive*> geometryItemsList;
    QHash<Primitive*, QIcon> itemIcons;

    void setupUI();
    void setupContextMenu();
};

#endif // ITEMSPANEL_H