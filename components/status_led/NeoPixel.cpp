/**
 * @file 
 * @date 2025-01-26
 * @author Philipp Bolte (philipp@bolte.engineer)
 * 
 * @brief Implementation of NeoPixel driver using RMT peripheral for ESP32.
 */

#include "NeoPixel.hpp"
#include "esp_log.h"

namespace components::StatusLed
{

    NeoPixel::NeoPixel(uint8_t gpioPin)
        : mGpioPin(8),
          mSimplEncoderCfg([this] {
              rmt_simple_encoder_config_t config{};
              config.callback = [](const void* data, size_t data_size, size_t symbols_written, size_t symbols_free, rmt_symbol_word_t* symbols, bool* done, void* arg) -> size_t
              {
                  return static_cast<NeoPixel*>(arg)->EncoderCallback(
                      data, data_size, symbols_written, symbols_free, symbols, done, arg);
              };
              config.arg = this;
              return config;
          }())
    {
        ESP_ERROR_CHECK(rmt_new_tx_channel(&mTxChannelConfig, &mLedChannel));

        ESP_LOGI(TAG, "Creating simple encoder");
        ESP_ERROR_CHECK(rmt_new_simple_encoder(&mSimplEncoderCfg, &mSimpleEncoder));

        ESP_LOGI(TAG, "Enable RMT TX channel");
        ESP_ERROR_CHECK(rmt_enable(mLedChannel));

        rmt_transmit(mLedChannel, mSimpleEncoder, reinterpret_cast<void*>(&mColor),
                     sizeof(mColor), &mTxConfig);
        rmt_tx_wait_all_done(mLedChannel, 1000);
    }

    bool NeoPixel::SetColor(const PixelData& color)
    {
        mColor = color;
        rmt_transmit(mLedChannel, mSimpleEncoder, reinterpret_cast<void*>(&mColor),
                     sizeof(mColor), &mTxConfig);
        rmt_tx_wait_all_done(mLedChannel, 1000);

        return true;
    }

    size_t NeoPixel::EncoderCallback(const void* data, size_t data_size, size_t symbols_written, size_t symbols_free, rmt_symbol_word_t* symbols, bool* done, void* arg)
    {
        // We need a minimum of 8 symbol spaces to encode a byte. We only
        // need one to encode a reset, but it's simpler to simply demand that
        // there are 8 symbol spaces free to write anything.
        if (symbols_free < 8)
        {
            return 0;
        }

        // We can calculate where in the data we are from the symbol pos.
        // Alternatively, we could use some counter referenced by the arg
        // parameter to keep track of this.
        size_t data_pos = symbols_written / 8;
        uint8_t* data_bytes = (uint8_t*)data;
        if (data_pos < data_size)
        {
            // Encode a byte
            size_t symbol_pos = 0;
            for (int bitmask = 0x80; bitmask != 0; bitmask >>= 1)
            {
                if (data_bytes[data_pos] & bitmask)
                {
                    symbols[symbol_pos++] = SYMBOL_ONE;
                }
                else
                {
                    symbols[symbol_pos++] = SYMBOL_ZERO;
                }
            }
            // We're done; we should have written 8 symbols.
            return symbol_pos;
        }
        else
        {
            // All bytes already are encoded.
            // Encode the reset, and we're done.
            symbols[0] = SYMBOL_RESET;
            *done = 1;  // Indicate end of the transaction.
            return 1;   // we only wrote one symbol
        }
    }

}

