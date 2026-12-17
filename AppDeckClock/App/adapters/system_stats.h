// CPU, RAM and system disk load of this PC, in percent; -1 when unknown.
#pragma once

struct SystemStats {
    int cpuLoad = -1;
    int ramLoad = -1;
    int diskLoad = -1;
};

// CPU load is measured since the previous call.
SystemStats system_stats_read();
