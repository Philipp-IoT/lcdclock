/**
 * @file
 * @date 2025-05-10
 * @author Philipp Bolte (philipp@bolte.engineer)
 *
 * @brief
 */

#include "qr_screen.hpp"
#include "qrcode.h"
#include "qrcodegen.h"

#include <vector>

namespace
{
    const char* TAG = "qr_screen";

    class QrImage : public St7789v::IImageConst
    {
    public:
        QrImage(esp_qrcode_handle_t qrCode)
        {
            if (qrCode != nullptr)
            {
                const std::array<uint8_t, 2> pixelBlack{0x00, 0x00};
                const std::array<uint8_t, 2> pixelWhite{0xFF, 0xFF};
                const auto scaleFactor = 3;

                auto size = esp_qrcode_get_size(qrCode);

                size = size * scaleFactor;

                mSize = size + 4;

                int border = 2;

                for (int y = -border; y < size + border; y += 1)
                {
                    for (int x = -border; x < size + border; x += 1)
                    {
                        bool pixelPresent = esp_qrcode_get_module(qrCode, x/scaleFactor, y/scaleFactor);
                        if (pixelPresent && (x >= 0) && (y >= 0))
                        {
                            mData.push_back(pixelBlack[0]);
                            mData.push_back(pixelBlack[1]);
                        }
                        else
                        {
                            mData.push_back(pixelWhite[0]);
                            mData.push_back(pixelWhite[1]);
                        }
                    }
                }
            }
        }

        uint16_t GetWidth() const override { return mSize; }
        uint16_t GetHeight() const override { return mSize; }
        std::span<const uint8_t> GetData() const override { return mData; }

    private:
        uint32_t mSize = 0;
        std::vector<uint8_t> mData;
    };

    QrImage sQrImage{nullptr};

    void qr_image_callback(esp_qrcode_handle_t qrcode)
    {
        auto size = esp_qrcode_get_size(qrcode);
        ESP_LOGI(TAG, "QR code size: %d", size);
        sQrImage = QrImage(qrcode);
    }

    static constexpr esp_qrcode_config_t QR_CONFIG { 
        .display_func = qr_image_callback, 
        .max_qrcode_version = 10, 
        .qrcode_ecc_level = ESP_QRCODE_ECC_LOW, 
    };

}

namespace QrScreen
{
    bool QrScreen::Generate(std::string_view text)
    {
        bool success = true;

        struct QrCodeBufferWrapper
        {
            uint8_t qrBuffer[qrcodegen_BUFFER_LEN_FOR_VERSION(QR_CONFIG.max_qrcode_version)];
            uint8_t tempBuffer[qrcodegen_BUFFER_LEN_FOR_VERSION(QR_CONFIG.max_qrcode_version)];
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
            success = qrcodegen_encodeText(text.data(), buffer->tempBuffer, buffer->qrBuffer, qrcodegen_Ecc_LOW,
                                           qrcodegen_VERSION_MIN, QR_CONFIG.max_qrcode_version,
                                           qrcodegen_Mask_AUTO, true);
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
