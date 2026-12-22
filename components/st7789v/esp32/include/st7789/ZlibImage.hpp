/**
 * @file
 * @brief RGB565 image decoded from zlib-compressed data
 */

#pragma once

#include "st7789/IImageConst.hpp"

#include <cstdint>
#include <span>
#include <vector>

namespace St7789v::Esp32
{

    /**
     * @brief Owns the decoded form of a zlib-compressed RGB565 image
     *
     * The source only describes persistent compressed asset data. This adapter
     * exposes decoded pixels through the regular image interface.
     */
    class ZlibImage final : public IImageConst
    {
    public:
        struct Source
        {
            uint16_t width;
            uint16_t height;
            std::span<const uint8_t> data;
        };

        explicit ZlibImage(const Source& source);

        uint16_t GetWidth() const override { return mWidth; }
        uint16_t GetHeight() const override { return mHeight; }
        std::span<const uint8_t> GetData() const override { return mData; }

    private:
        uint16_t mWidth;
        uint16_t mHeight;
        std::vector<uint8_t> mData;
    };

}  // namespace St7789v::Esp32
