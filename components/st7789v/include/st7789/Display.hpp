/**
 * @file
 * @date 2025-04-20
 * @author Philipp Bolte (philipp@bolte.engineer)
 *
 * @brief Display driver for ST7789V
 */

#pragma once

#include "IDisplayConfig.hpp"
#include "IImageConst.hpp"
#include "ITransport.hpp"
#include "ILogging.hpp"

namespace St7789v
{

    /// Display type and transport type independed functions for driving a ST7789V display
    class Display
    {
    public:
        /**
         * @brief Initialize the display
         * @param transport Transport layer
         * @param config Actual display variant configuration
         * @param logging Logger
         */
        Display(ITransport& transport, const IDisplayConfig& config, const ILogging& logging)
            : mTransport(transport), mConfig(config), mLogging(logging) {}

        /**
         * @brief Initializes the display
         * @note Ensure that the transport layer is initialized before, if required
         * @details Sends the display variant specific initialization sequence to the display
         */
        void Init();

        /**
         * @brief Write an image section to the display
         * 
         * @param image Image to be displayed
         * @param xOffset X offset of the image section
         * @param yOffset Y offset of the image section
         */
        void WriteImage(const IImageConst& image, uint32_t xOffset, uint32_t yOffset);

    private:
        ITransport& mTransport;
        const IDisplayConfig& mConfig;
        const ILogging& mLogging;
    };

}  // namespace St7798v
