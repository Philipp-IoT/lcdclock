/**
 * @file
 * @date 2026-12-23
 * @author Philipp Bolte (philipp@bolte.engineer)
 *
 * @brief Strict semantic-version parsing and numeric comparison for OTA
 */

#include "Version.hpp"

#include <charconv>
#include <system_error>
#include <tuple>

namespace Ota
{
    bool Version::TryParse(const char* text, Version& version)
    {
        if (text == nullptr)
        {
            return false;
        }

        // Delimiters and any suffix must be rejected so git-describe versions stay local-only
        const auto parsePart = [](const char*& current, uint32_t& value) {
            const char* const begin = current;
            while (*current >= '0' && *current <= '9')
            {
                ++current;
            }
            const auto result = std::from_chars(begin, current, value);
            return result.ec == std::errc{} && result.ptr == current && current != begin;
        };

        Version parsed{};
        const char* current = text;
        if (!parsePart(current, parsed.major) || *current++ != '.' ||
            !parsePart(current, parsed.minor) || *current++ != '.' ||
            !parsePart(current, parsed.patch) || *current != '\0')
        {
            return false;
        }

        version = parsed;
        return true;
    }

    bool Version::IsNewerThan(const Version& other) const
    {
        return std::tie(major, minor, patch) > std::tie(other.major, other.minor, other.patch);
    }
}
