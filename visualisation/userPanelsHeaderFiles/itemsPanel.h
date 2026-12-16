#ifndef ITEMSPANEL_H
#define ITEMSPANEL_H

#include "..\\userWidgetsHeaderFiles\\losmocListWidget.h"
#include "..\\..\\logic\\geometryModule\\header\\primitive.h"

#include <QWidget>
#include <QPoint>
#include <QList>
#include <QHash>

class ItemsPanel: public QWidget{
    Q_OBJECT
public:
    ItemsPanel(QWidget *parent = nullptr);
    ~ItemsPanel() override;

    QList<Primitive*> getAllPrimitives() const { return geometryItemsList; }

    void loadPrimitives(const QList<Primitive*> &prims);
    void clearPrimitives();

signals:
        void primitiveIsChecked(Primitive *primitive);
    void primitivesChanged();
    void noPrimitiveSelected();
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