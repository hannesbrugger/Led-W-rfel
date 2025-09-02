#ifndef LED_H
#define LED_H

#include "driver/rmt_tx.h"
#include "LEDEncoder.h"
#include "Color.h"
#include "Panels.h"

#include <array>
#include <cstring>

namespace led
{
    template <unsigned int GpioPin, uint16_t Leds>
    struct Strip final
    {
    public:
        // jetzt inline → keine extra Definition in .cpp nötig
        static inline uint8_t buffer[Leds][3] = {};

        Color color_off = Color(0, 0, 0);

        // Array für die Farben aller LEDs
        std::array<Color, Leds> led_colors{};

        Strip()
        {
            rmt_tx_channel_config_t channelConfig{};
            channelConfig.gpio_num = static_cast<gpio_num_t>(GpioPin);
            channelConfig.clk_src = RMT_CLK_SRC_APB; // Check Power Management

            channelConfig.resolution_hz = 10'000'000; // 10MHz -> 100ns period

#ifdef CHIP_ESP32S3
            channelConfig.mem_block_symbols = 48;
#else
            channelConfig.mem_block_symbols = 64;
#endif

            channelConfig.trans_queue_depth = 4;
            channelConfig.flags.invert_out = false;
            channelConfig.flags.with_dma = false;

            ESP_ERROR_CHECK(rmt_new_tx_channel(&channelConfig, &channel));

            transmitConfig.loop_count = 0;
            led_colors.fill(color_off); // Alle LEDs aus beim Start
        }

        void setLed(int x, int y, const Color &c, uint8_t panel)
        {
            int matrixIndex = x / 10;
            Panel p = panels[panel][matrixIndex];

            int localX = x - (matrixIndex * 10);
            int localY = y;

            int tx = localX;
            int ty = localY;

            if (p.rotate90)
            {
                int tmp = tx;
                tx = ty;
                ty = 9 - tmp;
            }
            if (p.rotate180)
            {
                tx = 9 - tx;
                ty = 9 - ty;
            }
            if (p.rotate270)
            {
                int tmp = tx;
                tx = 9 - ty;
                ty = tmp;
            }

            int localIndex = ty * 10 + tx;
            led_colors[p.originX + localIndex] = c;
        }

        void enable() const
        {
            ESP_ERROR_CHECK(rmt_enable(channel));
        }

        void disable() const
        {
            ESP_ERROR_CHECK(rmt_disable(channel));
        }

        void transmit()
        {
            for (int i = 0; i < 3; i++)
            {
                for (int i = 0; i < Leds; i++)
                {
                    auto grb = led_colors[i].asGRB();
                    std::memcpy(buffer[i], grb.data(), 3);
                }

                ESP_ERROR_CHECK(rmt_transmit(channel, &encoder, buffer, sizeof(Color) * Leds, &transmitConfig));
                ESP_ERROR_CHECK(rmt_tx_wait_all_done(channel, -1));
            }
        }

    private:
        rmt_channel_handle_t channel = nullptr;
        rmt_transmit_config_t transmitConfig{};
        LEDEncoder encoder{};
    };
}

#endif
