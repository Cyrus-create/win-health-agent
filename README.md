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
```

## 🚀 Step-by-Step Setup & Usage Guide

### Step 1: Clone or Open the Project Folder
Open Command Prompt (`cmd`) or PowerShell and navigate to the project root directory:
```cmd
git clone [https://github.com/Cyrus-create/win-health-agent.git](https://github.com/Cyrus-create/win-health-agent.git)
cd win-health-agent
```

### Step 2: Compile the C++ Source Code
Build the standalone executable (`sys_guard.exe`) using MinGW `g++` with C++17 support:
```cmd
g++ -std=c++17 -Iinclude src/*.cpp -o sys_guard.exe
```

### Step 3: Run a Manual Test
Execute the program once to verify cleanup and generate your first report (run your terminal as **Administrator** if you also want to clean `C:\Windows\Temp`):
```cmd
.\sys_guard.exe
```
> Once finished, `logs\monthly_health_report.txt` will automatically open in Notepad.

### Step 4: Set Up Automatic Monthly Execution
To schedule the agent to run automatically on the **1st day of every month at 9:00 AM**, run this command from inside the `win-health-agent` folder:
```cmd
schtasks /create /tn "MonthlyWinHealthAgent" /tr "%CD%\sys_guard.exe" /sc monthly /d 1 /st 09:00 /f
```

- **Verify the scheduled task:**
  ```cmd
  schtasks /query /tn "MonthlyWinHealthAgent"
  ```

- **Remove the scheduled task (if needed later):**
  ```cmd
  schtasks /delete /tn "MonthlyWinHealthAgent" /f
  ```