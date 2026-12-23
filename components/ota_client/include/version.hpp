#pragma once

#include <cstdint>

namespace Ota
{
    struct Version
    {
        uint32_t major{0};
        uint32_t minor{0};
        uint32_t patch{0};

        static bool TryParse(const char* text, Version& version);
        bool IsNewerThan(const Version& other) const;
    };
}
