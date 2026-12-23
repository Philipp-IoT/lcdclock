/**
 * @file
 * @date 2026-12-23
 * @author Philipp Bolte (philipp@bolte.engineer)
 *
 * @brief Content of the five clock displays
 */

#pragma once

#include <array>
#include <cstddef>
#include <functional>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <ctime>

#include "st7789/Display.hpp"
#include "st7789/ImageStatic.hpp"
#include "st7789/SpiBus.hpp"
#include "st7789/SpiTransport.hpp"
#include "st7789/ZlibImage.hpp"
#include "st7789/displays/Display1_14A.hpp"

#include "Backlight.hpp"
#include "StatusScreen.hpp"
#include "TextScreen.hpp"

#include "nixie/img_0.hpp"
#include "nixie/img_1.hpp"
#include "nixie/img_2.hpp"
#include "nixie/img_3.hpp"
#include "nixie/img_4.hpp"
#include "nixie/img_5.hpp"
#include "nixie/img_6.hpp"
#include "nixie/img_7.hpp"
#include "nixie/img_8.hpp"
#include "nixie/img_9.hpp"
#include "nixie/img_dot_bg.hpp"
#include "nixie/img_dot_on.hpp"

namespace Application
{

    /// Owns the displays and draws what it is given. Not thread safe.
    class ClockDisplay
    {
    public:
        ClockDisplay();

        /// Set up backlight, SPI and displays, all displays are blank afterwards
        void Init();

        /// Show the QR code for provisioning together with the status
        void ShowProvisioning(const std::string& qrCode, const StatusScreen::Status& status);

        /// Show only the status
        void ShowStatus(const StatusScreen::Status& status);

        /// Show the clock
        void ShowTime(const tm& time);

        /// Show a message instead of the status
        void ShowMessage(std::span<const std::string_view> lines);

    private:
        enum class DisplayState
        {
            PROVISIONING,  ///< QR code and status
            STATUS,        ///< Status only
            TIME,          ///< Clock
        };

        /// Displays from left to right
        enum Position : size_t
        {
            HOUR_TENS,
            HOUR_ONES,
            DOTS,
            MINUTE_TENS,
            MINUTE_ONES,
            POSITION_COUNT,
        };

        static constexpr Position STATUS_POSITION{HOUR_TENS};     ///< Shows the status and messages
        static constexpr Position QR_CODE_POSITION{MINUTE_ONES};  ///< Shows the QR code for provisioning

        // Blank all displays except the status display, overwrites the image buffer
        void BlankUnusedDisplays();

        // Decode an image into the image buffer and write it to a display
        void DrawImage(Position position, const St7789v::Esp32::ZlibImage::Source& source);

        // Overwrites the image buffer
        void DrawQrCode(const std::string& qrCode);
        void DrawStatus(const StatusScreen::Status& status);

        std::optional<DisplayState> mState;  ///< Empty until something is shown

        St7789v::ILogging& mLogging;

        Backlight mBacklight{GPIO_NUM_4};

        static constexpr St7789v::Esp32::SpiBusConfig GPIO_CONFIG_BASE{.mosi = GPIO_NUM_2,
                                                  .sclk = GPIO_NUM_0,
                                                  .dc = GPIO_NUM_3,
                                                  .reset = GPIO_NUM_1};  ///< GPIO configuration for the display

        St7789v::Esp32::SpiBus mBus{GPIO_CONFIG_BASE};  ///< SPI transport layer for the display
        
        /// One transport per display, in the order of Position
        std::array<St7789v::Esp32::SpiTransport, POSITION_COUNT> mTransports{{
            {mBus, GPIO_NUM_19},
            {mBus, GPIO_NUM_20},
            {mBus, GPIO_NUM_21},
            {mBus, GPIO_NUM_22},
            {mBus, GPIO_NUM_5},
        }};

        /// In the order of Position
        std::array<St7789v::Display, POSITION_COUNT> mDisplays{{
            {mTransports[0], sDisplayConfig, mLogging},
            {mTransports[1], sDisplayConfig, mLogging},
            {mTransports[2], sDisplayConfig, mLogging},
            {mTransports[3], sDisplayConfig, mLogging},
            {mTransports[4], sDisplayConfig, mLogging},
        }};

        static constexpr St7789v::Display1_14A::DisplayConfig sDisplayConfig{St7789v::Display1_14A::DisplayConfig()};  ///< Display configuration

        /// Shared by the clock images, the status text and the QR code, content is only valid until the next one is drawn
        St7789v::ImageStatic<sDisplayConfig.GetWidth(), sDisplayConfig.GetHeight()> mImageBuffer{};

        TextScreen::TextScreen mTextScreen{mImageBuffer};        ///< Text rendering
        StatusScreen::StatusScreen mStatusScreen{mTextScreen};    ///< Status text

        const std::array<std::reference_wrapper<const St7789v::Esp32::ZlibImage::Source>, 10> DIGIT_IMAGES = {
            std::cref(sNixie0), std::cref(sNixie1), std::cref(sNixie2),
            std::cref(sNixie3), std::cref(sNixie4), std::cref(sNixie5),
            std::cref(sNixie6), std::cref(sNixie7), std::cref(sNixie8),
            std::cref(sNixie9)};
    };

}
