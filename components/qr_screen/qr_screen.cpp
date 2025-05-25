/**
 * @file
 * @date 2025-05-10
 * @author Philipp Bolte (philipp@bolte.engineer)
 *
 * @brief
 */

#include "qr_screen.hpp"
#include "qrcode.h"

#include <vector>

namespace
{
    const char* TAG = "qr_screen";

    class QrImage : public St7789v::IImage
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
                unsigned char num = 0;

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
    QrScreen::QrScreen(std::string_view text)
    {
        esp_qrcode_config_t cfg = QR_CONFIG;
        esp_err_t state = esp_qrcode_generate(&cfg, text.data());

        if (state == ESP_OK)
        {
            ESP_LOGI(TAG, "QR code generated successfully");
        }
        else
        {
            ESP_LOGE(TAG, "Failed to generate QR code");
        }

    }

    St7789v::IImage& QrScreen::GetImage()
    {
        return sQrImage;
    }
}
