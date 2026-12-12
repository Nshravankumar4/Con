#include "DltLogger.h"
#include <QByteArray>
#include <QDebug>
#ifdef HAVE_DLT
#include <dlt/dlt.h>
DLT_DECLARE_CONTEXT(g_sfcContext);
#endif

void DltLogger::init()
{
#ifdef HAVE_DLT
    DLT_REGISTER_APP("SFCS", "Local SFC HMI Simulator");
    DLT_REGISTER_CONTEXT(g_sfcContext, "SFC1", "SFC client and HMI trace");
#endif
    info("Logger initialized");
}
void DltLogger::shutdown()
{
    info("Logger shutdown");
#ifdef HAVE_DLT
    DLT_UNREGISTER_CONTEXT(g_sfcContext);
    DLT_UNREGISTER_APP();
#endif
}
void DltLogger::info(const QString &message)
{
#ifdef HAVE_DLT
    const QByteArray bytes = message.toUtf8();
    DLT_LOG(g_sfcContext, DLT_LOG_INFO, DLT_STRING(bytes.constData()));
#else
    qInfo().noquote() << "[DLT-FALLBACK][INFO]" << message;
#endif
}
void DltLogger::warning(const QString &message)
{
#ifdef HAVE_DLT
    const QByteArray bytes = message.toUtf8();
    DLT_LOG(g_sfcContext, DLT_LOG_WARN, DLT_STRING(bytes.constData()));
#else
    qWarning().noquote() << "[DLT-FALLBACK][WARN]" << message;
#endif
}
