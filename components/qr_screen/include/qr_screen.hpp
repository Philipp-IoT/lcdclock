/**
 * @file 
 * @date 2025-05-10
 * @author Philipp Bolte (philipp@bolte.engineer)
 * 
 * @brief 
 */

#pragma once
#include <string_view>
#include <esp_log.h>
#include "st7789/IImage.hpp"
namespace QrScreen
{

    class QrScreen
    {
    public:
        
    QrScreen(St7789v::IImage &image) : mImage(image) {}
    
    bool Generate(std::string_view text);

    St7789v::IImageConst& GetImage() const { return mImage; }

    private:
        St7789v::IImage& mImage;

        bool RenderQrCode(const uint8_t* qrCodeBuffer);
    };
}

