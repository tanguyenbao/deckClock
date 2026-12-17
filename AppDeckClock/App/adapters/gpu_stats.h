// The first NVIDIA GPU, read through nvml.dll (part of the driver).
#pragma once
#include <QString>

struct GpuStats {
    QString name;        // empty when there is no NVIDIA GPU
    int load = -1;       // percent
    int temperature = -1;// degrees C
    int vramUsedMb = -1;
    int vramTotalMb = -1;
    int coreMhz = -1;
    int fanPercent = -1; // laptops often report none
    int powerW = -1;
};

GpuStats gpu_stats_read();
