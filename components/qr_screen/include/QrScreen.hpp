/**
 * @file
 * @date 2025-05-10
 * @author Philipp Bolte (philipp@bolte.engineer)
 *
 * @brief
 */

#pragma once
#include <esp_log.h>
#include <string_view>
#include <qrcodegen.h>
#include <st7789/IImage.hpp>

namespace QrScreen
{

    class QrScreen
    {
    public:
        QrScreen(St7789v::IImage& image) : mImage(image) {}

        bool Generate(std::string_view text);

        St7789v::IImageConst& GetImage() const { return mImage; }

    private:
        St7789v::IImage& mImage;

        bool RenderQrCode(const uint8_t* qrCodeBuffer);

        static constexpr qrcodegen_Ecc ECC_LEVEL{qrcodegen_Ecc_LOW};
        static constexpr int32_t MAX_QR_CODE_VERSION{10};
        static constexpr int32_t MIN_QR_CODE_VERSION{qrcodegen_VERSION_MIN};
        static constexpr qrcodegen_Mask MASK_SETTING{qrcodegen_Mask_AUTO};
    };
}
