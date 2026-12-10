#include <iostream>
#include <filesystem>
#include <fstream>
#include <ctime>
#include <iomanip>
#include <cstdlib>

#include "cleaner.h"
#include "health_monitor.h"
#include "security_audit.h"

namespace fs = std::filesystem;

int main() {
    fs::create_directories("logs");
    const std::string reportPath = "logs\\monthly_health_report.txt";
    std::ofstream report(reportPath);

    if (!report.is_open()) {
        std::cerr << "Error: Could not create health report file.\n";
        return 1;
    }

    std::time_t now = std::time(nullptr);
    char timeBuf[64];
    ctime_s(timeBuf, sizeof(timeBuf), &now);

    report << "==========================================\n";
    report << "   WINDOWS MONTHLY HEALTH & CLEANUP LOG   \n";
    report << "   Date: " << timeBuf;
    report << "==========================================\n\n";

    // 1. Safe Temp Cleanup
    uintmax_t totalFreed = runSafeCleanup();
    double freedMB = static_cast<double>(totalFreed) / (1024.0 * 1024.0);
    report << "[CLEANUP] Freed Temporary Space: " << std::fixed << std::setprecision(2) << freedMB << " MB\n\n";

    // 2. Disk & RAM Health
    checkSystemHealth(report);
    report << "\n";

    // 3. Available Upgrades & Security Status
    report << "[SECURITY & UPGRADES] Auditing Windows Defender and winget packages...\n";
    report.close();

    runSecurityAndUpgradeAudit(reportPath);

    // 4. Open summary report automatically
    std::string openCmd = "notepad.exe \"" + reportPath + "\"";
    std::system(openCmd.c_str());

    return 0;
}