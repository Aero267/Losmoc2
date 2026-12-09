#ifndef SETTINGSPANEL_H
#define SETTINGSPANEL_H

#include "..\\userWidgetsHeaderFiles\\losmocPushButton.h"
#include "..\\..\\logic\\geometryModule\\header\\primitive.h"

#include <QGroupBox>
#include <QGridLayout>
#include <QFormLayout>

class Mesh;

class SettingsPanel: public QWidget{
    Q_OBJECT
public:
    SettingsPanel(QWidget *parent = nullptr);
public slots:
    void processingOfChangedSettingsPanel(const QString &text, Primitive *primitive);
    void changeLabelPrimitiveOnListWidget(const QString &text);

    void addSquarePrimitiveSettings(Primitive* primitive);
    void addRectanglePrimitiveSettings(Primitive* primitive);
    void addCirclePrimitiveSettings(Primitive* primitive);
    void addLinePrimitiveSettings(Primitive* primitive);
    void addPolygonPrimitiveSettings(Primitive* primitive);
    void addImportPrimitiveSettings(Primitive* primitive);
    void addDomainPrimitiveSettings(Primitive* primitive);

    void showMeshSettings(Mesh *mesh);
    void showDefaultSettings();

    void clearSettings();
signals:
    void labelOfPrimitiveIsChanged();
    void buildAllRequested();
    void meshBuildRequested();
private:

    QGridLayout *groupBoxLayout;
    QGroupBox *groupBox;
    LosmocPushButton *buildButton;
    Mesh *currentMesh = nullptr;

    void setupUI();
    void clearGroupBox();
};

#endif // SETTINGSPANEL_H
