---

### 2. Header Files (`include\`)

#### `include\cleaner.h`
```cpp
#ifndef CLEANER_H
#define CLEANER_H

#include <filesystem>
#include <cstdint>

uintmax_t cleanTempDirectory(const std::filesystem::path& dirPath);
uintmax_t runSafeCleanup();

#endif