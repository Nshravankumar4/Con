#include "HmiController.h"
#include "SfcClient.h"
#include "DltLogger.h"

HmiController::HmiController(SfcClient *client, QObject *parent) : QObject(parent)
{
    connect(client, &SfcClient::valueUpdated, this, &HmiController::onSfcValueUpdated);
    DltLogger::info("Qt connect(): SFC valueUpdated connected to HMI controller");
}
void HmiController::onSfcValueUpdated(const QString &signalName, int value)
{
    DltLogger::info(QString("Qt slot: received %1 = %2").arg(signalName).arg(value));
    if (!m_hardwareOutputEnabled) {
        DltLogger::warning("HMI output blocked: simulated hardware/display fault");
        return;
    }
    if (signalName == "SPEED" && m_speed != value) {
        m_speed = value; emit speedChanged();
    } else if (signalName == "FUEL" && m_fuel != value) {
        m_fuel = value; emit fuelChanged();
    } else if (signalName == "ENGINE_TEMP" && m_engineTemp != value) {
        m_engineTemp = value; emit engineTempChanged();
    } else if (signalName == "WARNING" && m_warning != (value != 0)) {
        m_warning = (value != 0); emit warningChanged();
    } else if (signalName == "UID" && m_uid != value) {
        m_uid = value; emit uidChanged();
    }
}
void HmiController::setHardwareOutputEnabled(bool enabled)
{
    if (m_hardwareOutputEnabled == enabled) return;
    m_hardwareOutputEnabled = enabled;
    DltLogger::warning(enabled ? "Fault injection: HMI output ENABLED" : "Fault injection: HMI output DISABLED");
    emit hardwareOutputEnabledChanged();
}
void HmiController::logFromQml(const QString &message)
{
    DltLogger::info("QML: " + message);
}
