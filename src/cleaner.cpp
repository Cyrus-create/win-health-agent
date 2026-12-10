#include "cleaner.h"
#include <cstdlib>

namespace fs = std::filesystem;

uintmax_t cleanTempDirectory(const fs::path& dirPath) {
    uintmax_t freedBytes = 0;
    std::error_code ec;

    if (!fs::exists(dirPath, ec) || !fs::is_directory(dirPath, ec)) {
        return 0;
    }

    for (const auto& entry : fs::directory_iterator(dirPath, fs::directory_options::skip_permission_denied, ec)) {
        std::error_code itemEc;
        if (fs::is_regular_file(entry.path(), itemEc)) {
            uintmax_t fileSize = fs::file_size(entry.path(), itemEc);
            if (fs::remove(entry.path(), itemEc)) {
                freedBytes += fileSize;
            }
        } else if (fs::is_directory(entry.path(), itemEc)) {
            uintmax_t dirSize = 0;
            for (const auto& sub : fs::recursive_directory_iterator(entry.path(), fs::directory_options::skip_permission_denied, itemEc)) {
                if (fs::is_regular_file(sub.path(), itemEc)) {
                    dirSize += fs::file_size(sub.path(), itemEc);
                }
            }
            if (fs::remove_all(entry.path(), itemEc) > 0) {
                freedBytes += dirSize;
            }
        }
    }
    return freedBytes;
}

uintmax_t runSafeCleanup() {
    uintmax_t totalFreed = 0;
    char* tempEnv = nullptr;
    size_t len = 0;

    if (_dupenv_s(&tempEnv, &len, "TEMP") == 0 && tempEnv != nullptr) {
        totalFreed += cleanTempDirectory(tempEnv);
        free(tempEnv);
    }

    totalFreed += cleanTempDirectory("C:\\Windows\\Temp");
    return totalFreed;
}