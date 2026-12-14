#include "bmp280.h"
#include "config.h"
#include <stdint.h>
#include "driver/i2c.h"
#include "freertos/FreeRTOS.h"

#define PORT I2C_NUM_0

static uint16_t T1, P1;
static int16_t  T2, T3, P2, P3, P4, P5, P6, P7, P8, P9;

static esp_err_t rd(uint8_t reg, uint8_t *buf, size_t n) {
    return i2c_master_write_read_device(PORT, BMP280_ADDR, &reg, 1, buf, n, pdMS_TO_TICKS(100));
}
static esp_err_t wr(uint8_t reg, uint8_t val) {
    uint8_t b[2] = {reg, val};
    return i2c_master_write_to_device(PORT, BMP280_ADDR, b, 2, pdMS_TO_TICKS(100));
}

bool bmp280_init(void) {
    i2c_config_t c = {
        .mode = I2C_MODE_MASTER,
        .sda_io_num = I2C_SDA,
        .scl_io_num = I2C_SCL,
        .sda_pullup_en = GPIO_PULLUP_ENABLE,
        .scl_pullup_en = GPIO_PULLUP_ENABLE,
        .master.clk_speed = 100000,
    };
    i2c_param_config(PORT, &c);
    i2c_driver_install(PORT, c.mode, 0, 0, 0);

    uint8_t id = 0;
    if (rd(0xD0, &id, 1) != ESP_OK || (id != 0x58 && id != 0x60)) return false;   // chip ID check

    uint8_t k[24];
    if (rd(0x88, k, 24) != ESP_OK) return false;                                    // calibration data
    T1 = (uint16_t)(k[1] << 8 | k[0]);   T2 = (int16_t)(k[3] << 8 | k[2]);   T3 = (int16_t)(k[5] << 8 | k[4]);
    P1 = (uint16_t)(k[7] << 8 | k[6]);   P2 = (int16_t)(k[9] << 8 | k[8]);   P3 = (int16_t)(k[11] << 8 | k[10]);
    P4 = (int16_t)(k[13] << 8 | k[12]);  P5 = (int16_t)(k[15] << 8 | k[14]); P6 = (int16_t)(k[17] << 8 | k[16]);
    P7 = (int16_t)(k[19] << 8 | k[18]);  P8 = (int16_t)(k[21] << 8 | k[20]); P9 = (int16_t)(k[23] << 8 | k[22]);

    wr(0xF5, 0x00);      // config: no filter
    wr(0xF4, 0x57);      // ctrl_meas: temp x2, pressure x16, normal mode
    return true;
}

bool bmp280_read(float *temp_c, float *press_hpa) {
    uint8_t b[6];
    if (rd(0xF7, b, 6) != ESP_OK) return false;
    int32_t adc_p = ((int32_t)b[0] << 12) | ((int32_t)b[1] << 4) | (b[2] >> 4);
    int32_t adc_t = ((int32_t)b[3] << 12) | ((int32_t)b[4] << 4) | (b[5] >> 4);

    // Bosch datasheet floating-point compensation
    double v1 = (adc_t / 16384.0 - T1 / 1024.0) * T2;
    double v2 = (adc_t / 131072.0 - T1 / 8192.0) * (adc_t / 131072.0 - T1 / 8192.0) * T3;
    double t_fine = v1 + v2;
    *temp_c = (float)(t_fine / 5120.0);

    v1 = t_fine / 2.0 - 64000.0;
    v2 = v1 * v1 * P6 / 32768.0;
    v2 = v2 + v1 * P5 * 2.0;
    v2 = v2 / 4.0 + P4 * 65536.0;
    v1 = (P3 * v1 * v1 / 524288.0 + P2 * v1) / 524288.0;
    v1 = (1.0 + v1 / 32768.0) * P1;
    if (v1 == 0.0) return false;
    double p = 1048576.0 - adc_p;
    p = (p - v2 / 4096.0) * 6250.0 / v1;
    v1 = P9 * p * p / 2147483648.0;
    v2 = p * P8 / 32768.0;
    p = p + (v1 + v2 + P7) / 16.0;
    *press_hpa = (float)(p / 100.0);
    return true;
}