/**
 * @file
 * @brief Small C++ wrapper around zlib decompression
 */

#include "st7789/Zlib.hpp"

#include <zlib.h>

#include <limits>

namespace St7789v::Esp32
{

    bool Zlib::Decompress(std::span<const uint8_t> compressedData, std::span<uint8_t> output)
    {
        if (compressedData.empty() || output.empty() ||
            compressedData.size() > std::numeric_limits<uLong>::max() ||
            output.size() > std::numeric_limits<uLongf>::max())
        {
            return false;
        }

        uLongf outputSize = static_cast<uLongf>(output.size());
        const int result = uncompress(
            output.data(),
            &outputSize,
            compressedData.data(),
            static_cast<uLong>(compressedData.size()));

        return result == Z_OK && outputSize == output.size();
    }

}  // namespace St7789v::Esp32
