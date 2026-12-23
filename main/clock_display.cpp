/**
 * @file
 * @date 2026-12-23
 * @author Philipp Bolte (philipp@bolte.engineer)
 *
 * @brief Content of the five clock displays
 */

#include "clock_display.hpp"

#include <algorithm>

#include <freertos/FreeRTOS.h>
#include <freertos/task.h>

#include <esp_log.h>

#include "qr_screen.hpp"

using namespace St7789v;
using namespace St7789v::Esp32;
using namespace QrScreen;

namespace
{
    const char* TAG = "display";

    class EspLogging : public ILogging
    {
    public:
        void Log(Level level, const char* tag, const char* format, ...) const override
        {
            va_list args;
            va_start(args, format);
            switch (level)
            {
                case Level::Debug:
                    // Write LOG prefix with color
                    esp_log_write(ESP_LOG_DEBUG, tag, LOG_COLOR_D "D (%ld) %s: ", esp_log_timestamp(), tag);
                    esp_log_writev(ESP_LOG_DEBUG, tag, format, args);
                    esp_log_write(ESP_LOG_DEBUG, tag, LOG_RESET_COLOR "\n");
                    break;
                case Level::Info:
                    // Write LOG prefix with color
                    esp_log_write(ESP_LOG_INFO, tag, LOG_COLOR_I "I (%ld) %s: ", esp_log_timestamp(), tag);
                    esp_log_writev(ESP_LOG_INFO, tag, format, args);
                    esp_log_write(ESP_LOG_INFO, tag, LOG_RESET_COLOR "\n");
                    break;
                case Level::Warning:
                    // Write LOG prefix with color
                    esp_log_write(ESP_LOG_WARN, tag, LOG_COLOR_W "W (%ld) %s: ", esp_log_timestamp(), tag);
                    esp_log_writev(ESP_LOG_WARN, tag, format, args);
                    esp_log_write(ESP_LOG_WARN, tag, LOG_RESET_COLOR "\n");
                    break;
                case Level::Error:
                    // Write LOG prefix with color
                    esp_log_write(ESP_LOG_ERROR, tag, LOG_COLOR_E "E (%ld) %s: ", esp_log_timestamp(), tag);
                    esp_log_writev(ESP_LOG_ERROR, tag, format, args);
                    esp_log_write(ESP_LOG_ERROR, tag, LOG_RESET_COLOR "\n");
                    break;
                case Level::Critical:
                    // Write LOG prefix with color
                    esp_log_write(ESP_LOG_ERROR, tag, LOG_COLOR_E "E (%ld) %s: ", esp_log_timestamp(), tag);
                    esp_log_writev(ESP_LOG_ERROR, tag, format, args);
                    esp_log_write(ESP_LOG_ERROR, tag, LOG_RESET_COLOR "\n");
                    break;
            }
            va_end(args);
        }
    };

    EspLogging sLogging{};
}

namespace Application
{

    ClockDisplay::ClockDisplay()
        : mLogging{sLogging}
    {
    }

    void ClockDisplay::Init()
    {
        mBacklight.Init();
        mBus.Init();
        for (size_t i = 0; i < POSITION_COUNT; ++i)
        {
            mTransports[i].Init();
            mDisplays[i].Init();
        }

        vTaskDelay(pdMS_TO_TICKS(100));

        for (auto& display : mDisplays)
        {
            display.WriteImage(mImageBuffer, 0, 0);
        }
    }

    void ClockDisplay::ShowProvisioning(const std::string& qrCode, const StatusScreen::Status& status)
    {
        if (mState != DisplayState::PROVISIONING)
        {
            mState = DisplayState::PROVISIONING;
            BlankUnusedDisplays();
            DrawQrCode(qrCode);
            mStatusScreen.Invalidate();
        }
        DrawStatus(status);
    }

    void ClockDisplay::ShowStatus(const StatusScreen::Status& status)
    {
        if (mState != DisplayState::STATUS)
        {
            mState = DisplayState::STATUS;
            BlankUnusedDisplays();
            mStatusScreen.Invalidate();
        }
        DrawStatus(status);
    }

    void ClockDisplay::ShowMessage(std::span<const std::string_view> lines)
    {
        mState.reset();
        BlankUnusedDisplays();
        mTextScreen.Generate(lines);
        mDisplays[STATUS_POSITION].WriteImage(mTextScreen.GetImage(), 0, 0);
    }

    void ClockDisplay::DrawStatus(const StatusScreen::Status& status)
    {
        if (mStatusScreen.Update(status))
        {
            mDisplays[STATUS_POSITION].WriteImage(mTextScreen.GetImage(), 0, 0);
        }
    }

    void ClockDisplay::BlankUnusedDisplays()
    {
        std::ranges::fill(mImageBuffer.GetBuffer(), 0);
        for (size_t i = 0; i < POSITION_COUNT; ++i)
        {
            if (i != STATUS_POSITION)
            {
                mDisplays[i].WriteImage(mImageBuffer, 0, 0);
            }
        }
    }

    void ClockDisplay::DrawQrCode(const std::string& qrCode)
    {
        static St7789v::ImageStatic<sDisplayConfig.GetWidth(), sDisplayConfig.GetHeight()> qrCodeImage;

        ESP_LOGI(TAG, "QR code string: %s", qrCode.c_str());
        QrScreen::QrScreen qrScreen(qrCodeImage);

        qrScreen.Generate(qrCode);

        IImageConst& qrImage = qrScreen.GetImage();
        mDisplays[QR_CODE_POSITION].WriteImage(qrImage, 0, 0);
    }

    void ClockDisplay::ShowTime(const tm& time)
    {
        mState = DisplayState::TIME;

        DrawImage(HOUR_TENS, DIGIT_IMAGES[time.tm_hour / 10]);
        DrawImage(HOUR_ONES, DIGIT_IMAGES[time.tm_hour % 10]);
        DrawImage(DOTS, (time.tm_sec % 2 == 0) ? sNixiedot_on : sNixiedot_bg);
        DrawImage(MINUTE_TENS, DIGIT_IMAGES[time.tm_min / 10]);
        DrawImage(MINUTE_ONES, DIGIT_IMAGES[time.tm_min % 10]);
    }

    void ClockDisplay::DrawImage(Position position, const ZlibImage::Source& source)
    {
        const ZlibImage image{source, mImageBuffer.GetBuffer()};
        mDisplays[position].WriteImage(image, 0, 0);
    }

}  // namespace Application
