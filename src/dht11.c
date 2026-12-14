#include "dht11.h"
#include "config.h"
#include <stdint.h>
#include "driver/gpio.h"
#include "esp_rom_sys.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static portMUX_TYPE mux = portMUX_INITIALIZER_UNLOCKED;

// Returns how long (in ~us) the pin stayed at `level`, or -1 on timeout
static int wait_level(int level, int timeout_us) {
    int t = 0;
    while (gpio_get_level(DHT_PIN) == level) {
        if (++t > timeout_us) return -1;
        esp_rom_delay_us(1);
    }
    return t;
}

bool dht11_read(float *temp_c, float *hum_pct) {
    uint8_t d[5] = {0};
    bool ok = true;

    gpio_set_pull_mode(DHT_PIN, GPIO_PULLUP_ONLY);
    gpio_set_direction(DHT_PIN, GPIO_MODE_INPUT_OUTPUT_OD);
    gpio_set_level(DHT_PIN, 0);                 // start signal: hold low > 18 ms
    vTaskDelay(pdMS_TO_TICKS(20));

    portENTER_CRITICAL(&mux);                   // timing-critical section (~4 ms)
    gpio_set_level(DHT_PIN, 1);                 // release the line
    esp_rom_delay_us(30);
    if (wait_level(1, 100) < 0 || wait_level(0, 100) < 0 || wait_level(1, 100) < 0) {
        ok = false;                             // no response from sensor
    }
    for (int i = 0; ok && i < 40; i++) {
        if (wait_level(0, 70) < 0) { ok = false; break; }   // 50 us low gap
        int high = wait_level(1, 100);                       // 26 us = 0, 70 us = 1
        if (high < 0) { ok = false; break; }
        d[i / 8] = (uint8_t)((d[i / 8] << 1) | (high > 40 ? 1 : 0));
    }
    portEXIT_CRITICAL(&mux);

    if (!ok) return false;
    if ((uint8_t)(d[0] + d[1] + d[2] + d[3]) != d[4]) return false;   // checksum
    *hum_pct = d[0] + d[1] / 10.0f;
    *temp_c  = d[2] + d[3] / 10.0f;
    return true;
}