/**
 * @file 
 * @date 2025-04-20
 * @author Philipp Bolte (philipp@bolte.engineer)
 * 
 * @brief Display driver for ST7789V  
 */

#pragma once

#include "ITransport.hpp"
#include "IDisplayConfig.hpp"
#include "IImage.hpp"

namespace St7789v
{
    class Display
    {
        public:
            Display(ITransport& transport, const IDisplayConfig& config)
                : mTransport(transport), mConfig(config) {}

            void Init();

            void WriteImage(const IImage& image, uint32_t xOffset, uint32_t yOffset);
        
        private:
            ITransport& mTransport;
            const IDisplayConfig& mConfig;
    };

} // namespace St7798v
