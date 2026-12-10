#include "security_audit.h"
#include <cstdlib>

void runSecurityAndUpgradeAudit(const std::string& reportPath) {
    std::string wingetCmd = "winget upgrade >> \"" + reportPath + "\"";
    std::system(wingetCmd.c_str());

    std::string defenderCmd =
        "powershell -NoProfile -Command \"Get-MpComputerStatus | "
        "Select-Object AntivirusEnabled, RealTimeProtectionEnabled, QuickScanAge | "
        "Out-File -Append -Encoding utf8 '" + reportPath + "'\"";
    std::system(defenderCmd.c_str());
}