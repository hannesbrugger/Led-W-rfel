#include "esp_log.h"
#include "esp_system.h"
#include "esp_chip_info.h"
#include "esp_flash.h"
#include "driver/rmt_tx.h"
#include "soc/clk_tree_defs.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "led/Color.h"
#include "led/Strip.h"

#include <cmath>
#include <thread>

#define PLOTTING

const char *TAG = "Main";

extern "C" void app_main()
{
    ESP_LOGI(TAG, "Minimum free heap size: %" PRIu32 " bytes\n", esp_get_minimum_free_heap_size());

    led::Strip<GPIO_LED, LED_COUNT> led{};
    led.enable();

    ESP_LOGI(TAG, "Minimum free heap size: %" PRIu32 " bytes\n", esp_get_minimum_free_heap_size());

#ifdef PLOTTING

    // Beispiel: Matrix 60 x 10 (600 LEDs)
    for (int y = 0; y < 10; ++y)
    {
        for (int x = 0; x < 40; ++x)
        {
            led::Color c;
            int index = y * 40 + x;        // lineares Index (nur zum Berechnen der Farbe)
            int hue = (index * 360) / 400; // Regenbogen
            c.setFromHSV(hue, 1.0, 0.1);   // hue ∈ [0..360], saturation=1.0, value=0.1

            // Panel 0 als Beispiel nehmen
            led.setLed(x, y, c, 5);

            led.transmit();
            vTaskDelay(100 / portTICK_PERIOD_MS); // 100 ms warten

            ESP_LOGI(TAG, "Sende LED-Daten (transmit)");
            fflush(stdout);
        }
    }

#endif

    // send out color

    // std::this_thread::sleep_for(std::chrono::milliseconds(10));

    led.disable();
}