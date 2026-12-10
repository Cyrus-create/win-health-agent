# 🛡️ Windows Health & Cleanup Agent (C++)

A lightweight, modular C++17 system maintenance utility for Windows 11. Built to run monthly via Windows Task Scheduler to safely clear temporary cache files, monitor disk and memory health, audit Windows Security status, and check for pending application updates without touching personal files.

## ✨ Features
- **Safe Temporary File Cleaner:** Cleans `%TEMP%` and `C:\Windows\Temp` via `std::filesystem` while skipping locked/active files—strictly leaving user folders untouched.
- **Hardware & Resource Telemetry:** Queries `GetDiskFreeSpaceExA` and `GlobalMemoryStatusEx` through the Windows API to report `C:` drive free space and RAM usage.
- **Security & Upgrade Audit:** Verifies Windows Defender real-time protection status and checks for available software updates via `winget upgrade`.
- **Automated Monthly Reporting:** Outputs a timestamped report (`logs/monthly_health_report.txt`) and opens it automatically upon completion.

## 📂 Project Structure
```text
win-health-agent/
├── .gitignore
├── README.md
├── include/
│   ├── cleaner.h
│   ├── health_monitor.h
│   └── security_audit.h
└── src/
    ├── main.cpp
    ├── cleaner.cpp
    ├── health_monitor.cpp
    └── security_audit.cpp