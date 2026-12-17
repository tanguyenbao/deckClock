#include "system_stats.h"

#include <QDir>
#include <QStorageInfo>
#include <qt_windows.h>

namespace {
quint64 system_stats_ticks(const FILETIME &time)
{
    return (quint64(time.dwHighDateTime) << 32) | time.dwLowDateTime;
}
}

SystemStats system_stats_read()
{
    static quint64 previousIdle = 0;
    static quint64 previousTotal = 0;
    SystemStats stats;

    FILETIME idleTime, kernelTime, userTime;
    if (GetSystemTimes(&idleTime, &kernelTime, &userTime)) {
        const quint64 idle = system_stats_ticks(idleTime);
        const quint64 total = system_stats_ticks(kernelTime) + system_stats_ticks(userTime); // kernel includes idle
        if (previousTotal != 0 && total > previousTotal)
            stats.cpuLoad = int(100 - (idle - previousIdle) * 100 / (total - previousTotal));
        previousIdle = idle;
        previousTotal = total;
    }

    MEMORYSTATUSEX memory{};
    memory.dwLength = sizeof(memory);
    if (GlobalMemoryStatusEx(&memory))
        stats.ramLoad = int(memory.dwMemoryLoad);

    const QStorageInfo disk(QDir::rootPath());
    if (disk.isValid() && disk.bytesTotal() > 0)
        stats.diskLoad = int(100 - disk.bytesAvailable() * 100 / disk.bytesTotal());
    return stats;
}
