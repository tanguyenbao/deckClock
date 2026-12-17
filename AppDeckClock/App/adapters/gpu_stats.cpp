#include "gpu_stats.h"

#include <qt_windows.h>

// The few NVML declarations used here, so the CUDA toolkit is not needed.
namespace {
using NvmlDevice = void *;
struct NvmlUtilization { unsigned int gpu; unsigned int memory; };
struct NvmlMemory { unsigned long long total; unsigned long long free; unsigned long long used; };
constexpr int NvmlSuccess = 0;
constexpr int NvmlTemperatureGpu = 0;
constexpr int NvmlClockGraphics = 0;

struct Nvml {
    int (*init)() = nullptr;
    int (*handle)(unsigned int, NvmlDevice *) = nullptr;
    int (*name)(NvmlDevice, char *, unsigned int) = nullptr;
    int (*utilization)(NvmlDevice, NvmlUtilization *) = nullptr;
    int (*temperature)(NvmlDevice, int, unsigned int *) = nullptr;
    int (*memory)(NvmlDevice, NvmlMemory *) = nullptr;
    int (*clock)(NvmlDevice, int, unsigned int *) = nullptr;
    int (*fan)(NvmlDevice, unsigned int *) = nullptr;
    int (*power)(NvmlDevice, unsigned int *) = nullptr;
    NvmlDevice device = nullptr;
};

template <typename Function>
void gpu_stats_symbol(HMODULE library, const char *name, Function &out)
{
    out = reinterpret_cast<Function>(reinterpret_cast<void *>(GetProcAddress(library, name)));
}

Nvml gpu_stats_load()
{
    Nvml nvml;
    HMODULE library = LoadLibraryExW(L"nvml.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!library) // older drivers
        library = LoadLibraryW(L"C:\\Program Files\\NVIDIA Corporation\\NVSMI\\nvml.dll");
    if (!library)
        return nvml;
    gpu_stats_symbol(library, "nvmlInit_v2", nvml.init);
    gpu_stats_symbol(library, "nvmlDeviceGetHandleByIndex_v2", nvml.handle);
    gpu_stats_symbol(library, "nvmlDeviceGetName", nvml.name);
    gpu_stats_symbol(library, "nvmlDeviceGetUtilizationRates", nvml.utilization);
    gpu_stats_symbol(library, "nvmlDeviceGetTemperature", nvml.temperature);
    gpu_stats_symbol(library, "nvmlDeviceGetMemoryInfo", nvml.memory);
    gpu_stats_symbol(library, "nvmlDeviceGetClockInfo", nvml.clock);
    gpu_stats_symbol(library, "nvmlDeviceGetFanSpeed", nvml.fan);
    gpu_stats_symbol(library, "nvmlDeviceGetPowerUsage", nvml.power);
    if (!nvml.init || !nvml.handle || nvml.init() != NvmlSuccess || nvml.handle(0, &nvml.device) != NvmlSuccess)
        nvml.device = nullptr;
    return nvml;
}
}

GpuStats gpu_stats_read()
{
    static const Nvml nvml = gpu_stats_load();
    GpuStats stats;
    if (!nvml.device)
        return stats;

    char name[96] = {};
    if (nvml.name && nvml.name(nvml.device, name, sizeof(name)) == NvmlSuccess)
        stats.name = QString::fromUtf8(name);
    NvmlUtilization utilization{};
    if (nvml.utilization && nvml.utilization(nvml.device, &utilization) == NvmlSuccess)
        stats.load = int(utilization.gpu);
    unsigned int value = 0;
    if (nvml.temperature && nvml.temperature(nvml.device, NvmlTemperatureGpu, &value) == NvmlSuccess)
        stats.temperature = int(value);
    NvmlMemory memory{};
    if (nvml.memory && nvml.memory(nvml.device, &memory) == NvmlSuccess) {
        stats.vramUsedMb = int(memory.used >> 20);
        stats.vramTotalMb = int(memory.total >> 20);
    }
    if (nvml.clock && nvml.clock(nvml.device, NvmlClockGraphics, &value) == NvmlSuccess)
        stats.coreMhz = int(value);
    if (nvml.fan && nvml.fan(nvml.device, &value) == NvmlSuccess)
        stats.fanPercent = int(value);
    if (nvml.power && nvml.power(nvml.device, &value) == NvmlSuccess)
        stats.powerW = int(value / 1000); // milliwatts
    return stats;
}
