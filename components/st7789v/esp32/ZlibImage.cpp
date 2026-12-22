/**
 * @file
 * @brief RGB565 image decoded from zlib-compressed data
 */

#include "st7789/ZlibImage.hpp"

#include "st7789/Zlib.hpp"

namespace St7789v::Esp32
{

    ZlibImage::ZlibImage(const Source& source)
        : mWidth(source.width), mHeight(source.height)
    {
        mData.resize(static_cast<size_t>(mWidth) * mHeight * 2);
        if (!Zlib::Decompress(source.data, mData))
        {
            mData.clear();
        }
    }

}  // namespace St7789v::Esp32
