#include "health_monitor.h"
#include <windows.h>
#include <iomanip>

void checkSystemHealth(std::ofstream& report) {
    ULARGE_INTEGER freeBytesAvailable, totalNumberOfBytes, totalNumberOfFreeBytes;
    if (GetDiskFreeSpaceExA("C:\\", &freeBytesAvailable, &totalNumberOfBytes, &totalNumberOfFreeBytes)) {
        double freeGB = static_cast<double>(totalNumberOfFreeBytes.QuadPart) / (1024.0 * 1024.0 * 1024.0);
        double totalGB = static_cast<double>(totalNumberOfBytes.QuadPart) / (1024.0 * 1024.0 * 1024.0);
        report << "[STORAGE] C: Drive Free: " << std::fixed << std::setprecision(2)
               << freeGB << " GB / " << totalGB << " GB\n";
    }

    MEMORYSTATUSEX memInfo;
    memInfo.dwLength = sizeof(MEMORYSTATUSEX);
    if (GlobalMemoryStatusEx(&memInfo)) {
        double totalRAM = static_cast<double>(memInfo.ullTotalPhys) / (1024.0 * 1024.0 * 1024.0);
        report << "[MEMORY]  RAM Load: " << memInfo.dwMemoryLoad << "% (Total: "
               << std::fixed << std::setprecision(1) << totalRAM << " GB)\n";
    }
}