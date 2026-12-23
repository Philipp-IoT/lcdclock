/**
 * @file
 * @date 2026-12-23
 * @author Philipp Bolte (philipp@bolte.engineer)
 *
 * @brief Strict semantic-version parsing and numeric comparison for OTA
 */

#pragma once

#include <cstdint>

namespace Ota
{
    /// Release version consisting of exactly three unsigned numeric components
    struct Version
    {
        uint32_t major{0};  ///< Major release number
        uint32_t minor{0};  ///< Minor release number
        uint32_t patch{0};  ///< Patch release number

        /**
         * @brief Parse a release version without accepting prefixes or suffixes
         *
         * @param text Null-terminated version string, for example "1.10.0"
         * @param version Destination written only after a successful parse
         * @return True for a valid release version, false for local or malformed versions
         */
        static bool TryParse(const char* text, Version& version);

        /**
         * @brief Compare versions numerically instead of lexicographically
         *
         * @param other Version to compare against
         * @return True if this version is newer than the other version
         */
        bool IsNewerThan(const Version& other) const;
    };
}
