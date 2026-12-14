# ESP32 Fire Safety Gateway and IoT Monitoring System

An IoT-based fire safety and environmental monitoring system built using **ESP32, ESP-IDF, FreeRTOS and MQTT**. The system provides real-time flame detection, temperature, humidity and atmospheric pressure monitoring, local buzzer alerts, remote Telegram notifications and web-based monitoring dashboards.

The project combines embedded systems, real-time operating systems, sensor interfacing, wireless communication and IoT cloud-style monitoring using a self-hosted server stack.

> **Safety Notice:** This is an educational prototype, not a certified fire alarm. It must not replace certified smoke detectors, fire alarms or other approved fire safety equipment.

---

## 1. Project Demonstration

### Hardware Implementation

The complete hardware prototype integrates the ESP32, environmental sensors, flame sensor, TFT display, touch module, relay and buzzer.

![ESP32 Fire Safety Gateway Hardware](docs/images/wiring.jpeg)

*Figure 1: Complete hardware implementation of the ESP32 Fire Safety Gateway.*

### TFT Display and Telegram Notifications

The system displays live sensor readings and alert conditions locally while sending notifications remotely through Telegram.

| TFT Display | Telegram Notifications |
|---|---|
| ![TFT Display](docs/images/tft-alert.jpeg) | ![Telegram Alerts](docs/images/telegram.jpeg) |
| Real-time sensor readings and system status | Fire alerts, gateway offline and recovery notifications |

### IoT Monitoring Dashboards

The monitoring system provides real-time visualization through Node-RED and historical sensor data analysis through Grafana.

| Node-RED Live Dashboard | Grafana Monitoring |
|---|---|
| ![Node-RED Dashboard](docs/images/Dashboard.png) | ![Grafana Dashboard](docs/images/grafana.png) |
| Live temperature, humidity, pressure and alert status | Historical sensor readings and time-series graphs |

---

## 2. Key Features

- **Real-Time Fire Detection:** Detects flame using a digital flame sensor.
- **Local Safety Mechanism:** Activates the buzzer through a relay independently of Wi-Fi and server availability.
- **Environmental Monitoring:** Measures temperature, humidity and atmospheric pressure.
- **TFT Display:** Displays live readings and system status.
- **Touch-Based Alarm Silence:** Allows temporary buzzer silencing for two minutes while the alert remains active.
- **Three-Level Alert System:** OK, WARNING and CRITICAL.
- **Telegram Notifications:** Sends remote fire alerts, gateway offline notifications and recovery messages.
- **MQTT Communication:** Transmits sensor readings and device status to the MQTT broker.
- **Device Offline Detection:** Uses MQTT Last Will functionality to identify gateway disconnection.
- **Node-RED Dashboard:** Provides live monitoring of sensor parameters.
- **InfluxDB Integration:** Stores historical sensor readings.
- **Grafana Visualization:** Displays historical data through time-series graphs.
- **FreeRTOS Multitasking:** Separates safety, sensor, network and display operations into independent tasks.

---

## 3. System Architecture

The system consists of four major sections:

1. **Sensor and Hardware Layer:** ESP32 interfaces with the flame sensor, DHT11, BMP280 and touch module.
2. **Local Safety Layer:** Processes flame detection and controls the relay and buzzer.
3. **Communication Layer:** Sends sensor readings and device status through MQTT.
4. **Monitoring and Notification Layer:** Node-RED processes incoming data, InfluxDB stores readings, Grafana visualizes historical data and Telegram sends alerts.

### System Block Diagram

```mermaid
flowchart TD
    A[Flame Sensor] --> E[ESP32 Gateway]
    B[DHT11 Sensor] --> E
    C[BMP280 Sensor] --> E
    D[Touch Sensor] --> E

    E --> F[FreeRTOS Tasks]

    F --> G[Relay and Buzzer]
    F --> H[TFT Display]
    F --> I[Wi-Fi and MQTT]

    I --> J[Mosquitto MQTT Broker]
    J --> K[Node-RED]

    K --> L[InfluxDB]
    L --> M[Grafana Dashboard]
    K --> N[Telegram Notifications]
    K --> O[Node-RED Dashboard]
```

**Important:** The local flame detection and buzzer control operate on the ESP32. Network connectivity is used for remote monitoring and notifications, not for the primary local alarm operation.

---

## 4. Technologies and Protocols Used

| Category | Technology |
|---|---|
| Microcontroller | DOIT ESP32 DevKit V1 |
| Programming Language | Embedded C |
| Framework | ESP-IDF |
| Operating System | FreeRTOS |
| Development Environment | VS Code and PlatformIO |
| Wireless Communication | Wi-Fi 2.4 GHz |
| Messaging Protocol | MQTT 3.1.1 |
| MQTT Broker | Eclipse Mosquitto |
| IoT Flow Processing | Node-RED |
| Database | InfluxDB 2 |
| Visualization | Grafana |
| Notifications | Telegram Bot API |
| Display Communication | SPI |
| Sensor Communication | I2C and Digital GPIO |
| Server Deployment | Docker Compose |

---

## 5. Hardware Components

| Component | Purpose |
|---|---|
| ESP32 DevKit V1 | Main controller |
| DHT11 | Temperature and humidity measurement |
| BMP280 | Atmospheric pressure measurement |
| Flame Sensor | Flame detection |
| ST7735 TFT Display | Local data visualization |
