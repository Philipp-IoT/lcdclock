/**
 * @file
 * @brief Small C++ wrapper around zlib decompression
 */

#pragma once

#include <cstdint>
#include <span>

namespace St7789v::Esp32
{

    class Zlib
    {
    public:
        /**
         * @brief Decompress a zlib stream into a caller-provided buffer
         *
         * @param compressedData Zlib-compressed input data
         * @param output Output buffer, already sized to the expected raw data size
         * @return True when decompression succeeds and fills the complete output buffer
         */
        static bool Decompress(std::span<const uint8_t> compressedData, std::span<uint8_t> output);
    };

}  // namespace St7789v::Esp32
