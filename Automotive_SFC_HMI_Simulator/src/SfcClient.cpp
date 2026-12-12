#include "SfcClient.h"
#include "DltLogger.h"
#include <QStringList>

SfcClient::SfcClient(QObject *parent) : QObject(parent)
{
    m_values.insert("SPEED", 0);
    m_values.insert("FUEL", 75);
    m_values.insert("ENGINE_TEMP", 85);
    m_values.insert("WARNING", 0);
    m_values.insert("UID", 1001);
}
void SfcClient::initialize()
{
    if (m_initialized) return;
    m_initialized = true;
    DltLogger::info("SFC Init: client initialized");
    emit initializedChanged();
    for (auto it = m_values.cbegin(); it != m_values.cend(); ++it)
        emit valueUpdated(it.key(), it.value());
}
void SfcClient::update()
{
    if (!m_initialized) {
        DltLogger::warning("SFC Update requested before Init");
        return;
    }
    m_demoSpeed += 10;
    if (m_demoSpeed > 160) m_demoSpeed = 0;
    DltLogger::info("SFC Update: cyclic update started");
    setValue("SPEED", m_demoSpeed);
    setValue("FUEL", qMax(0, 75 - m_demoSpeed / 4));
    setValue("ENGINE_TEMP", 85 + (m_demoSpeed / 20));
    setValue("WARNING", m_demoSpeed >= 120 ? 1 : 0);
    setValue("UID", m_demoSpeed >= 120 ? 2001 : 1001);
    DltLogger::info("SFC Update: cyclic update completed");
}
void SfcClient::setValue(const QString &signalName, int value)
{
    static const QStringList supported{"SPEED", "FUEL", "ENGINE_TEMP", "WARNING", "UID"};
    if (!supported.contains(signalName)) {
        DltLogger::warning("SFC Set: unknown signal " + signalName);
        return;
    }
    m_values.insert(signalName, value);
    DltLogger::info(QString("SFC Set: %1 = %2").arg(signalName).arg(value));
    emit valueUpdated(signalName, value);
}
int SfcClient::getValue(const QString &signalName) const
{
    const int value = m_values.value(signalName, -1);
    DltLogger::info(QString("SFC Get: %1 = %2").arg(signalName).arg(value));
    return value;
}
