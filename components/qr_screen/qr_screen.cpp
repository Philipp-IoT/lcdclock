/**
 * @file
 * @date 2025-05-10
 * @author Philipp Bolte (philipp@bolte.engineer)
 *
 * @brief
 */

#include "qr_screen.hpp"

#include <vector>

namespace
{
    const char* TAG = "qr_screen";
}

namespace QrScreen
{
    bool QrScreen::Generate(std::string_view text)
    {
        bool success = true;

        struct QrCodeBufferWrapper
        {
            uint8_t qrBuffer[qrcodegen_BUFFER_LEN_FOR_VERSION(MAX_QR_CODE_VERSION)];
            uint8_t tempBuffer[qrcodegen_BUFFER_LEN_FOR_VERSION(MAX_QR_CODE_VERSION)];
        };

        void* bufferRaw = calloc(1, sizeof(QrCodeBufferWrapper));
        if (bufferRaw == nullptr)
        {
            ESP_LOGE(TAG, "Failed to allocate memory for QR code buffer");
            success = false;
        }

        QrCodeBufferWrapper* buffer = static_cast<QrCodeBufferWrapper*>(bufferRaw);

        if (success)
        {
            success = qrcodegen_encodeText(text.data(), buffer->tempBuffer, buffer->qrBuffer, ECC_LEVEL,
                                           MIN_QR_CODE_VERSION, MAX_QR_CODE_VERSION,
                                           MASK_SETTING, true);
        }

        if(success)
        {
            RenderQrCode(buffer->qrBuffer);
        }

        if(bufferRaw != nullptr)
        {
            free(bufferRaw);
        }

        return success;
    }

    bool QrScreen::RenderQrCode(const uint8_t* qrCodeBuffer)
    {
        bool success = true;
        if (qrCodeBuffer != nullptr)
        {              
            const int border = 6;
            const auto sizeQr = qrcodegen_getSize(qrCodeBuffer);
            const auto scaleFactorX = mImage.GetWidth() / (sizeQr + (2 * border));
            const auto scaleFactorY = mImage.GetHeight() / (sizeQr + (2 * border));
            const auto scaleFactor = std::min(scaleFactorX, scaleFactorY);
            const auto sizeImg = sizeQr * scaleFactor;
            const auto xOffset = (mImage.GetWidth() - (sizeImg)) / 2;
            const auto yOffset = (mImage.GetHeight() - (sizeImg)) / 2;


            for (int y = -border; y < sizeImg + border; y += 1)
            {
                for (int x = -border; x < sizeImg + border; x += 1)
                {

                    const auto xImg = border + xOffset + x;
                    const auto yImg = border + yOffset + y;
                    const auto xQr = x / scaleFactor;
                    const auto yQr = y / scaleFactor;

                    if ((x >= 0) &&
                        (y >= 0) &&
                        (x < sizeImg) &&
                        (y < sizeImg) && 
                        qrcodegen_getModule(qrCodeBuffer, xQr, yQr))
                    {
                        mImage.SetPixel(xImg, yImg, 0x0000);
                    }
                    else
                    {
                        mImage.SetPixel(xImg, yImg, 0xFFFF);
                    }
                }
            }
        }
        else
        {
            ESP_LOGE(TAG, "QR code buffer is null");
            success = false;
        }

        return success;
    }

}
