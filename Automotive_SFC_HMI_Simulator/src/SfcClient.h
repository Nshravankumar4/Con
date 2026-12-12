#pragma once
#include <QObject>
#include <QHash>
#include <QString>

class SfcClient : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool initialized READ initialized NOTIFY initializedChanged)
public:
    explicit SfcClient(QObject *parent = nullptr);
    bool initialized() const { return m_initialized; }
    Q_INVOKABLE void setValue(const QString &signalName, int value);
    Q_INVOKABLE int getValue(const QString &signalName) const;
public slots:
    void initialize();
    void update();
signals:
    void valueUpdated(const QString &signalName, int value);
    void initializedChanged();
private:
    bool m_initialized = false;
    int m_demoSpeed = 40;
    QHash<QString, int> m_values;
};
