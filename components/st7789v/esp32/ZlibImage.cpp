/**
 * @file
 * @brief RGB565 image decoded from zlib-compressed data
 */

#include "st7789/ZlibImage.hpp"

#include "st7789/Zlib.hpp"

namespace St7789v::Esp32
{

    ZlibImage::ZlibImage(const Source& source, std::span<uint8_t> decodedData)
        : mWidth(source.width), mHeight(source.height), mData(decodedData)
    {
        const size_t requiredSize = static_cast<size_t>(mWidth) * mHeight * 2;
        if (mData.size() != requiredSize || !Zlib::Decompress(source.data, mData))
        {
            mData = {};
        }
    }

}  // namespace St7789v::Esp32
