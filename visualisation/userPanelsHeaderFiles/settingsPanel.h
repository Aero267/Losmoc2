#ifndef SETTINGSPANEL_H
#define SETTINGSPANEL_H

#include "..\\userWidgetsHeaderFiles\\losmocPushButton.h"
#include "..\\..\\logic\\geometryModule\\header\\primitive.h"

#include <QGroupBox>
#include <QGridLayout>

#include <functional>

class Mesh;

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

private:
    enum class BuildAction { None, Geometry, Mesh };

    QGroupBox *groupBox;
    QGridLayout *groupBoxLayout;
    Mesh *currentMesh = nullptr;
    int currentRow = 0;   // счётчик строк, чтобы не передавать &row в каждый метод

    void setupUI();
    void clearGroupBox();

    // --- Хелперы для построения UI ---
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

    // --- Конкретные типы настроек ---
    void addSquarePrimitiveSettings(Primitive *primitive);
    void addRectanglePrimitiveSettings(Primitive *primitive);
    void addCirclePrimitiveSettings(Primitive *primitive);
    void addLinePrimitiveSettings(Primitive *primitive);
    void addPolygonPrimitiveSettings(Primitive *primitive);
    void addDomainPrimitiveSettings(Primitive *primitive);
};

#endif // SETTINGSPANEL_H