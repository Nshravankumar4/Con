#pragma once
#include <QString>

class DltLogger
{
public:
    static void init();
    static void shutdown();
    static void info(const QString &message);
    static void warning(const QString &message);
};
