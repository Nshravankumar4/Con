#pragma once
#include <QObject>
#include <QString>
class SfcClient;

class HmiController : public QObject
{
    Q_OBJECT
    Q_PROPERTY(int speed READ speed NOTIFY speedChanged)
    Q_PROPERTY(int fuel READ fuel NOTIFY fuelChanged)
    Q_PROPERTY(int engineTemp READ engineTemp NOTIFY engineTempChanged)
    Q_PROPERTY(bool warning READ warning NOTIFY warningChanged)
    Q_PROPERTY(int uid READ uid NOTIFY uidChanged)
    Q_PROPERTY(bool hardwareOutputEnabled READ hardwareOutputEnabled NOTIFY hardwareOutputEnabledChanged)
public:
    explicit HmiController(SfcClient *client, QObject *parent = nullptr);
    int speed() const { return m_speed; }
    int fuel() const { return m_fuel; }
    int engineTemp() const { return m_engineTemp; }
    bool warning() const { return m_warning; }
    int uid() const { return m_uid; }
    bool hardwareOutputEnabled() const { return m_hardwareOutputEnabled; }
    Q_INVOKABLE void setHardwareOutputEnabled(bool enabled);
    Q_INVOKABLE void logFromQml(const QString &message);
signals:
    void speedChanged();
    void fuelChanged();
    void engineTempChanged();
    void warningChanged();
    void uidChanged();
    void hardwareOutputEnabledChanged();
private slots:
    void onSfcValueUpdated(const QString &signalName, int value);
private:
    int m_speed = 0;
    int m_fuel = 0;
    int m_engineTemp = 0;
    bool m_warning = false;
    int m_uid = 1001;
    bool m_hardwareOutputEnabled = true;
};
