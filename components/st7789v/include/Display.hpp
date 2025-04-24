/**
 * @file
 * @date 2025-04-20
 * @author Philipp Bolte (philipp@bolte.engineer)
 *
 * @brief Display driver for ST7789V
 */

#pragma once

#include "IDisplayConfig.hpp"
#include "IImage.hpp"
#include "ITransport.hpp"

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
         */
        Display(ITransport& transport, const IDisplayConfig& config)
            : mTransport(transport), mConfig(config) {}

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
        void WriteImage(const IImage& image, uint32_t xOffset, uint32_t yOffset);

    private:
        ITransport& mTransport;
        const IDisplayConfig& mConfig;
    };

}  // namespace St7798v
