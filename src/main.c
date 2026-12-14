#include <stdio.h>
#include <string.h>
#include <math.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "esp_timer.h"
#include "esp_wifi.h"
#include "esp_event.h"
#include "esp_netif.h"
#include "nvs_flash.h"
#include "mqtt_client.h"

#include "config.h"
#include "secrets.h"
#include "dht11.h"
#include "bmp280.h"
#include "st7735.h"

static const char *TAG = "fire";

typedef struct {
    float   temperature;
    float   humidity;
    float   pressure;
    bool    flame;       // confirmed (debounced) flame
    bool    silenced;    // buzzer silenced by touch
    uint8_t level;       // 0 = OK, 1 = WARNING (high temp), 2 = CRITICAL (flame)
} sensor_data_t;

static sensor_data_t shared;
static SemaphoreHandle_t data_mutex;
static volatile bool wifi_up = false, mqtt_up = false;
static esp_mqtt_client_handle_t mqtt = NULL;

static sensor_data_t snapshot(void) {
    sensor_data_t c;
    xSemaphoreTake(data_mutex, portMAX_DELAY);
    c = shared;
    xSemaphoreGive(data_mutex);
    return c;
}
static int64_t now_ms(void) { return esp_timer_get_time() / 1000; }

// ============ TASK 1: slow sensors, every 2 s ============
static void task_sensors(void *arg) {
    bool bmp_ok = bmp280_init();
    if (!bmp_ok) ESP_LOGW(TAG, "BMP280 not found (check wiring / address 0x76 or 0x77)");
    for (;;) {
        float t = 0, h = 0, bt = 0, pr = 0;
        bool dht_ok = dht11_read(&t, &h);
        bool bmp_read_ok = bmp_ok && bmp280_read(&bt, &pr);

        xSemaphoreTake(data_mutex, portMAX_DELAY);
        if (dht_ok) { shared.temperature = t; shared.humidity = h; }
        if (bmp_read_ok) shared.pressure = pr;
        xSemaphoreGive(data_mutex);

        ESP_LOGI(TAG, "T=%.1fC H=%.0f%% P=%.0fhPa (dht %s, bmp %s)", t, h, pr,
                 dht_ok ? "ok" : "FAIL", bmp_read_ok ? "ok" : "FAIL");
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}

// ============ TASK 2: safety watchdog, every 200 ms, highest priority ============
// Reads the flame pin directly and drives the buzzer relay. No network involved.
static void task_safety(void *arg) {
    int on_cnt = 0, off_cnt = 0;
    bool flame_alarm = false, silenced = false, last_touch = false;
    int64_t silence_start = 0;

    for (;;) {
        bool raw = (gpio_get_level(FLAME_PIN) == FLAME_ACTIVE_LEVEL);
        if (raw) {
            off_cnt = 0;
            if (on_cnt < 1000) on_cnt++;
            if (on_cnt >= FLAME_CONFIRM) flame_alarm = true;        // debounce: confirm
        } else {
            on_cnt = 0;
            if (off_cnt < 1000) off_cnt++;
            if (off_cnt >= FLAME_CLEAR) flame_alarm = false;        // hysteresis: hold before clearing
        }

        sensor_data_t d = snapshot();
        uint8_t level = 0;
        if (d.temperature > TEMP_WARN) level = 1;
        if (flame_alarm) level = 2;

        // Touch silences the buzzer; detection and alerts continue
        bool touch = gpio_get_level(TOUCH_PIN) == 1;
        int64_t now = now_ms();
        if (touch && !last_touch && level == 2) { silenced = true; silence_start = now; }
        last_touch = touch;
        if (level != 2 || now - silence_start > SILENCE_MS) silenced = false;

        gpio_set_level(BUZZER_RELAY_PIN, (level == 2 && !silenced) ? RELAY_ON : RELAY_OFF);

        xSemaphoreTake(data_mutex, portMAX_DELAY);
        shared.flame = flame_alarm;
        shared.silenced = silenced;
        shared.level = level;
        xSemaphoreGive(data_mutex);

        vTaskDelay(pdMS_TO_TICKS(200));
    }
}

// ============ TASK 3: TFT display, every 500 ms ============
static void task_display(void *arg) {
    static float hist[TFT_W];
    const int gy = 66, gh = 42;
#define GY(t) (gy + gh - 1 - (int)((fminf(fmaxf((t), 10.0f), 50.0f) - 10.0f) / 40.0f * (gh - 2)))

    for (;;) {
        sensor_data_t d = snapshot();
        memmove(hist, hist + 1, (TFT_W - 1) * sizeof(float));
        hist[TFT_W - 1] = d.temperature;

        uint16_t col = d.level == 2 ? C_RED : d.level == 1 ? C_ORANGE : C_GREEN;
        const char *title = d.level == 2 ? (d.silenced ? "SILENCED" : "FIRE ALERT")
                          : d.level == 1 ? "HIGH TEMP" : "ALL CLEAR";

        gfx_clear(C_BLACK);
        gfx_fill_rect(0, 0, TFT_W, 22, col);
        gfx_text(6, 4, 2, C_BLACK, title);

        gfx_printf(2, 28, 1, C_WHITE, "TEMP %.1fC  HUM %.0f%%", d.temperature, d.humidity);
        gfx_printf(2, 40, 1, C_WHITE, "PRESS %.0f HPA", d.pressure);
        gfx_text(2, 52, 1, C_WHITE, "FLAME:");
        gfx_text(2 + 7 * 6, 52, 1, d.flame ? C_RED : C_GREEN, d.flame ? "DETECTED" : "NONE");

        gfx_rect(0, gy, TFT_W, gh, C_DKGREY);
        gfx_hline(1, GY(TEMP_WARN), TFT_W - 2, C_ORANGE);
        for (int x = 1; x < TFT_W; x++) {
            if (hist[x - 1] <= 0 || hist[x] <= 0) continue;
            gfx_line(x - 1, GY(hist[x - 1]), x, GY(hist[x]), C_CYAN);
        }
        gfx_text(2, gy + gh + 3, 1, C_GREY, "TEMPERATURE HISTORY");

        gfx_text(2, 120, 1, wifi_up ? C_GREEN : C_RED, wifi_up ? "WIFI OK" : "WIFI --");
        gfx_text(60, 120, 1, mqtt_up ? C_GREEN : C_RED, mqtt_up ? "MQTT OK" : "MQTT --");

        st7735_flush();
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

// ============ NETWORK ============
static void wifi_event_handler(void *arg, esp_event_base_t base, int32_t id, void *data) {
    if (base == WIFI_EVENT && id == WIFI_EVENT_STA_START) {
        esp_wifi_connect();
    } else if (base == WIFI_EVENT && id == WIFI_EVENT_STA_DISCONNECTED) {
        wifi_up = false;                       // task_network retries with backoff
    } else if (base == IP_EVENT && id == IP_EVENT_STA_GOT_IP) {
        wifi_up = true;
        ESP_LOGI(TAG, "WiFi connected");
    }
}

static void wifi_start(void) {
    ESP_ERROR_CHECK(esp_netif_init());
    ESP_ERROR_CHECK(esp_event_loop_create_default());
    esp_netif_create_default_wifi_sta();
    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(esp_wifi_init(&cfg));
    ESP_ERROR_CHECK(esp_event_handler_register(WIFI_EVENT, ESP_EVENT_ANY_ID, wifi_event_handler, NULL));
    ESP_ERROR_CHECK(esp_event_handler_register(IP_EVENT, IP_EVENT_STA_GOT_IP, wifi_event_handler, NULL));

    wifi_config_t wc = {0};
    strncpy((char *)wc.sta.ssid, WIFI_SSID, sizeof(wc.sta.ssid) - 1);
    strncpy((char *)wc.sta.password, WIFI_PASS, sizeof(wc.sta.password) - 1);
    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));
    ESP_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_STA, &wc));
    ESP_ERROR_CHECK(esp_wifi_start());
}

static void mqtt_event_handler(void *arg, esp_event_base_t base, int32_t id, void *data) {
    switch ((esp_mqtt_event_id_t)id) {
    case MQTT_EVENT_CONNECTED:
        mqtt_up = true;
        esp_mqtt_client_publish(mqtt, TOPIC_STATUS, "online", 0, 1, 1);   // retained
        ESP_LOGI(TAG, "MQTT connected");
        break;
    case MQTT_EVENT_DISCONNECTED:
        mqtt_up = false;
        break;
    default:
        break;
    }
}

static void mqtt_start(void) {
    bool auth = strlen(MQTT_USER) > 0;
    esp_mqtt_client_config_t cfg = {
        .broker.address.hostname = MQTT_HOST,
        .broker.address.port = MQTT_PORT,
        .broker.address.transport = MQTT_TRANSPORT_OVER_TCP,
        .credentials.client_id = DEVICE_ID,
        .credentials.username = auth ? MQTT_USER : NULL,
        .credentials.authentication.password = auth ? MQTT_PASS : NULL,
        .session.keepalive = 15,
        .session.last_will.topic = TOPIC_STATUS,       // broker publishes "offline" if we vanish
        .session.last_will.msg = "offline",
        .session.last_will.msg_len = 7,
        .session.last_will.qos = 1,
        .session.last_will.retain = 1,
        .network.reconnect_timeout_ms = 5000,          // fixed-interval auto reconnect
    };
    mqtt = esp_mqtt_client_init(&cfg);
    esp_mqtt_client_register_event(mqtt, ESP_EVENT_ANY_ID, mqtt_event_handler, NULL);
    esp_mqtt_client_start(mqtt);
}

static int wifi_rssi(void) {
    wifi_ap_record_t ap;
    return esp_wifi_sta_get_ap_info(&ap) == ESP_OK ? ap.rssi : 0;
}

// ============ TASK 4: network supervisor + publisher ============
static void task_network(void *arg) {
    wifi_start();
    bool mqtt_started = false;
    uint8_t last_level = 0;
    int64_t last_pub = 0, last_try = 0;
    int backoff = 2;                                   // seconds, doubles up to 60

    for (;;) {
        int64_t now = now_ms();
        if (!wifi_up) {
            if (now - last_try > backoff * 1000LL) {
                last_try = now;
                esp_wifi_connect();
                backoff = backoff * 2 > 60 ? 60 : backoff * 2;
            }
        } else {
            backoff = 2;
            if (!mqtt_started) { mqtt_start(); mqtt_started = true; }
        }

        if (mqtt_up) {
            sensor_data_t d = snapshot();
            // publish every 5 s, or immediately when the alert level changes
            if (d.level != last_level || now - last_pub >= PUBLISH_MS) {
                char buf[192];
                snprintf(buf, sizeof(buf),
                    "{\"temp\":%.1f,\"hum\":%.1f,\"pressure\":%.1f,\"flame\":%d,"
                    "\"level\":%d,\"silenced\":%d,\"rssi\":%d}",
                    d.temperature, d.humidity, d.pressure, d.flame ? 1 : 0,
                    d.level, d.silenced ? 1 : 0, wifi_rssi());
                esp_mqtt_client_publish(mqtt, TOPIC_DATA, buf, 0, 0, 0);
                last_pub = now;
                last_level = d.level;
            }
        }
        vTaskDelay(pdMS_TO_TICKS(200));
    }
}

// ============ ENTRY POINT ============
void app_main(void) {
    // Buzzer relay OFF before anything else so it never chirps at boot
    gpio_config_t out = { .pin_bit_mask = 1ULL << BUZZER_RELAY_PIN, .mode = GPIO_MODE_OUTPUT };
    gpio_config(&out);
    gpio_set_level(BUZZER_RELAY_PIN, RELAY_OFF);

    gpio_config_t flame = {
        .pin_bit_mask = 1ULL << FLAME_PIN, .mode = GPIO_MODE_INPUT,
        .pull_up_en = (FLAME_ACTIVE_LEVEL == 0) ? GPIO_PULLUP_ENABLE : GPIO_PULLUP_DISABLE,
        .pull_down_en = (FLAME_ACTIVE_LEVEL == 1) ? GPIO_PULLDOWN_ENABLE : GPIO_PULLDOWN_DISABLE,
    };
    gpio_config(&flame);

    gpio_config_t touch = {
        .pin_bit_mask = 1ULL << TOUCH_PIN, .mode = GPIO_MODE_INPUT,
        .pull_down_en = GPIO_PULLDOWN_ENABLE,          // unconnected = never triggers
    };
    gpio_config(&touch);

    esp_err_t r = nvs_flash_init();
    if (r == ESP_ERR_NVS_NO_FREE_PAGES || r == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        ESP_ERROR_CHECK(nvs_flash_init());
    }

    data_mutex = xSemaphoreCreateMutex();
    if (!st7735_init()) ESP_LOGE(TAG, "TFT init failed (check wiring / memory)");

    // Safety task first: it must run even if everything else fails
    xTaskCreate(task_safety,  "safety",  3072, NULL, 5, NULL);
    xTaskCreate(task_sensors, "sensors", 4096, NULL, 4, NULL);
    xTaskCreate(task_network, "network", 6144, NULL, 3, NULL);
    xTaskCreate(task_display, "display", 4096, NULL, 2, NULL);
}

