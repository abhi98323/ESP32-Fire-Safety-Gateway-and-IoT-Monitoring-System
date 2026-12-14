#pragma once
// ---- Pins ----
#define DHT_PIN           4
#define FLAME_PIN         27
#define BUZZER_RELAY_PIN  25
#define TOUCH_PIN         32
#define I2C_SDA           21
#define I2C_SCL           22
#define TFT_CS            5
#define TFT_DC            16
#define TFT_RST           17
#define TFT_SCK           18
#define TFT_MOSI          23
#define BMP280_ADDR       0x76         // try 0x77 if not found

// ---- Display (landscape 160x128) ----
#define TFT_W             160
#define TFT_H             128
#define TFT_MADCTL        0xA8         // try 0xA0 if red and blue are swapped

// ---- Polarity (flip if your modules behave opposite) ----
#define RELAY_ON            1       // use 0 for active-low relay modules
#define RELAY_OFF           0
#define FLAME_ACTIVE_LEVEL  0       // most flame modules output LOW on fire

// ---- Safety logic (watchdog runs every 200 ms) ----
#define FLAME_CONFIRM     2            // reads in a row to confirm (400 ms)
#define FLAME_CLEAR       25           // clear reads before alarm drops (5 s)
#define TEMP_WARN         35.0f
#define SILENCE_MS        12000      // touch silences the buzzer for 2 min

// ---- Network ----
#define PUBLISH_MS        5000
#define DEVICE_ID         "esp32_room1"
#define TOPIC_DATA        "gateway/room1/readings"
#define TOPIC_STATUS      "gateway/room1/status"