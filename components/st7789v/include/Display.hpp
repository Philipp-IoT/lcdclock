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

namespace St7789v
{

    class Display
    {
        public:
            Display(ITransport& transport, const IDisplayConfig& config)
                : mTransport(transport), mConfig(config) {}

            void Init()
            {
                
                for (const auto& frame : mConfig.GetInitializationSequence())
                {
                    mTransport.Write(frame);
                }
            }
        
        private:
            ITransport& mTransport;
            const IDisplayConfig& mConfig;
    };

} // namespace St7798v
