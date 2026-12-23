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

#include "driver/gpio.h"
#include "driver/ledc.h"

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

    void WriteZlibImage(Display& display, const ZlibImage::Source& source, std::span<uint8_t> decodedData)
    {
        ZlibImage image{source, decodedData};
        display.WriteImage(image, 0, 0);
    }
}

namespace Application
{

    ClockDisplay::ClockDisplay()
        : mLogging{sLogging},
          mDisplay(mTransport, sDisplayConfig, mLogging),
          mDisplay2(mTransport2, sDisplayConfig, mLogging),
          mDisplay3(mTransport3, sDisplayConfig, mLogging),
          mDisplay4(mTransport4, sDisplayConfig, mLogging),
          mDisplay5(mTransport5, sDisplayConfig, mLogging)
    {
    }

    void ClockDisplay::Init()
    {
        ledc_timer_config_t ledcTimerConfig = {};
        ledcTimerConfig.speed_mode = LEDC_LOW_SPEED_MODE;
        ledcTimerConfig.duty_resolution = LEDC_TIMER_10_BIT;
        ledcTimerConfig.timer_num = LEDC_TIMER_0;
        ledcTimerConfig.freq_hz = 1000;
        ledcTimerConfig.clk_cfg = LEDC_AUTO_CLK;
        ESP_ERROR_CHECK(ledc_timer_config(&ledcTimerConfig));

        ledc_channel_config_t ledcChannelConfig = {};
        ledcChannelConfig.gpio_num = GPIO_NUM_4;  // Backlight pin
        ledcChannelConfig.speed_mode = LEDC_LOW_SPEED_MODE;
        ledcChannelConfig.channel = LEDC_CHANNEL_0;
        ledcChannelConfig.timer_sel = LEDC_TIMER_0;
        ledcChannelConfig.duty = 512;
        ledcChannelConfig.hpoint = 0;
        ledcChannelConfig.sleep_mode = LEDC_SLEEP_MODE_NO_ALIVE_NO_PD;
        ESP_ERROR_CHECK(ledc_channel_config(&ledcChannelConfig));

        mBus.Init();
        mTransport.Init();
        mDisplay.Init();
        mTransport2.Init();
        mDisplay2.Init();
        mTransport3.Init();
        mDisplay3.Init();
        mTransport4.Init();
        mDisplay4.Init();
        mTransport5.Init();
        mDisplay5.Init();

        vTaskDelay(pdMS_TO_TICKS(100));

        mDisplay.WriteImage(mImageBuffer, 0, 0);
        mDisplay2.WriteImage(mImageBuffer, 0, 0);
        mDisplay3.WriteImage(mImageBuffer, 0, 0);
        mDisplay4.WriteImage(mImageBuffer, 0, 0);
        mDisplay5.WriteImage(mImageBuffer, 0, 0);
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
        mDisplay5.WriteImage(mTextScreen.GetImage(), 0, 0);
    }

    void ClockDisplay::DrawStatus(const StatusScreen::Status& status)
    {
        if (mStatusScreen.Update(status))
        {
            mDisplay5.WriteImage(mTextScreen.GetImage(), 0, 0);
        }
    }

    void ClockDisplay::BlankUnusedDisplays()
    {
        std::ranges::fill(mImageBuffer.GetBuffer(), 0);
        mDisplay.WriteImage(mImageBuffer, 0, 0);
        mDisplay2.WriteImage(mImageBuffer, 0, 0);
        mDisplay3.WriteImage(mImageBuffer, 0, 0);
        mDisplay4.WriteImage(mImageBuffer, 0, 0);
    }

    void ClockDisplay::DrawQrCode(const std::string& qrCode)
    {
        static St7789v::ImageStatic<sDisplayConfig.GetWidth(), sDisplayConfig.GetHeight()> qrCodeImage;

        ESP_LOGI(TAG, "QR code string: %s", qrCode.c_str());
        QrScreen::QrScreen qrScreen(qrCodeImage);

        qrScreen.Generate(qrCode);

        IImageConst& qrImage = qrScreen.GetImage();
        mDisplay.WriteImage(qrImage, 0, 0);
    }

    void ClockDisplay::ShowTime(const tm& time)
    {
        mState = DisplayState::TIME;

        // Output current second 
        int currentSecond = time.tm_min % 10;  // Get the last digit of the minute
        WriteZlibImage(mDisplay, DIGIT_IMAGES[currentSecond].get(), mImageBuffer.GetBuffer());

        int currentSecond2 = (time.tm_min / 10) % 10;  // Get the minute tens digit
        WriteZlibImage(mDisplay2, DIGIT_IMAGES[currentSecond2].get(), mImageBuffer.GetBuffer());

        int second_even = time.tm_sec % 2;
        if (second_even)
        {
            WriteZlibImage(mDisplay3, sNixiedot_bg, mImageBuffer.GetBuffer());
        }
        else
        {
            WriteZlibImage(mDisplay3, sNixiedot_on, mImageBuffer.GetBuffer());
        }

        int currentMinute = time.tm_hour % 10;  // Get the last digit of the hour
        WriteZlibImage(mDisplay4, DIGIT_IMAGES[currentMinute].get(), mImageBuffer.GetBuffer());

        int currentMinute2 = (time.tm_hour / 10) % 10;  // Get the hour tens digit
        WriteZlibImage(mDisplay5, DIGIT_IMAGES[currentMinute2].get(), mImageBuffer.GetBuffer());
    }

}  // namespace Application
