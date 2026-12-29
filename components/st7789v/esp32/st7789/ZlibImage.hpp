/**
 * @file
 * @brief RGB565 image decoded from zlib-compressed data
 */

#pragma once

#include "st7789/IImageConst.hpp"

#include <cstdint>
#include <span>

namespace St7789v::Esp32
{

    /**
     * @brief Decodes a zlib-compressed RGB565 image into caller-provided storage
     *
     * The source only describes persistent compressed asset data. The caller
     * owns the decoded pixel storage and can reuse it for subsequent images.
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

        /**
         * @brief Decode an image without allocating heap memory
         *
         * @param source Persistent compressed image asset
         * @param decodedData Buffer for width * height * 2 decoded bytes. It
         *        must remain valid while this image is used.
         */
        ZlibImage(const Source& source, std::span<uint8_t> decodedData);

        uint16_t GetWidth() const override { return mWidth; }
        uint16_t GetHeight() const override { return mHeight; }
        std::span<const uint8_t> GetData() const override { return mData; }

    private:
        uint16_t mWidth;
        uint16_t mHeight;
        std::span<uint8_t> mData;
    };

}  // namespace St7789v::Esp32
