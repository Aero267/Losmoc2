#ifndef SETTINGSPANEL_H
#define SETTINGSPANEL_H

#include "..\\userWidgetsHeaderFiles\\losmocPushButton.h"
#include "..\\..\\logic\\geometryModule\\header\\primitive.h"

#include <QGroupBox>
#include <QGridLayout>

#include <functional>

class Mesh;
class Domain;

class SettingsPanel: public QWidget {
    Q_OBJECT
public:
    SettingsPanel(QWidget *parent = nullptr);

public slots:
    void processingOfChangedSettingsPanel(Primitive *primitive);
    void showMeshSettings(Mesh *mesh);
    void showDefaultSettings();
    void clearSettings();

signals:
    void labelOfPrimitiveIsChanged();
    void buildAllRequested();
    void meshBuildRequested();
    void exportMeshRequested();
    void geometryChanged();   // <-- НОВОЕ: исходный примитив области изменён

private:
    enum class BuildAction { None, Geometry, Mesh };

    QGroupBox *groupBox;
    QGridLayout *groupBoxLayout;
    Mesh *currentMesh = nullptr;
    Domain *editingDomain = nullptr;  // <-- НОВОЕ: если != nullptr, редактируем часть этой области
    int currentRow = 0;

    void setupUI();
    void clearGroupBox();

    // --- Хелперы ---
    void addHeader(const QString &title,
                   BuildAction build = BuildAction::None,
                   const QString &buttonText = QString(),
                   const QString &buttonIcon = QString());
    void addNameRow(const QString &value,
                    std::function<void(const QString &)> onChange);
    void addComboRow(const QString &label, const QStringList &items,
                     const QString &current,
                     std::function<void(const QString &)> onChange);
    void addSpinRow(const QString &label, double value,
                    double min, double max, int decimals,
                    std::function<void(double)> onChange,
                    const QString &suffix = QString());
    void addInfoRow(const QString &text,
                    Qt::Alignment align = Qt::AlignLeft);
    void addBackToDomainRow();        // <-- НОВОЕ
    void notifySourceChanged();       // <-- НОВОЕ

    // --- Конкретные типы ---
    void addSquarePrimitiveSettings(Primitive *primitive);
    void addRectanglePrimitiveSettings(Primitive *primitive);
    void addCirclePrimitiveSettings(Primitive *primitive);
    void addLinePrimitiveSettings(Primitive *primitive);
    void addPolygonPrimitiveSettings(Primitive *primitive);
    void addDomainPrimitiveSettings(Primitive *primitive);

    // --- Редактирование исходных примитивов ---
    void editSourcePrimitive(Primitive *primitive);
    void returnToDomainSettings();
};

#endif // SETTINGSPANEL_H