# 🔥 ESP32 Fire Safety Gateway

### IoT-Based Fire Detection and Environmental Monitoring System

\<p align="center">   \<strong>Real-Time Fire Detection • Environmental Monitoring • MQTT • Cloud-Based Visualization\</strong> \</p>

\<p align="center">   \<img src="[https://img.shields.io/badge/Platform-ESP32-orange?style=for-the-badge&logo=espressif](https://img.shields.io/badge/Platform-ESP32-orange?style=for-the-badge\&logo=espressif)" />   \<img src="[https://img.shields.io/badge/Framework-ESP--IDF-blue?style=for-the-badge](https://img.shields.io/badge/Framework-ESP--IDF-blue?style=for-the-badge)" />   \<img src="[https://img.shields.io/badge/Language-C-00599C?style=for-the-badge&logo=c](https://img.shields.io/badge/Language-C-00599C?style=for-the-badge\&logo=c)" />   \<img src="[https://img.shields.io/badge/RTOS-FreeRTOS-green?style=for-the-badge](https://img.shields.io/badge/RTOS-FreeRTOS-green?style=for-the-badge)" />   \<img src="[https://img.shields.io/badge/Protocol-MQTT-purple?style=for-the-badge](https://img.shields.io/badge/Protocol-MQTT-purple?style=for-the-badge)" />   \<img src="[https://img.shields.io/badge/License-MIT-yellow?style=for-the-badge](https://img.shields.io/badge/License-MIT-yellow?style=for-the-badge)" /> \</p>

---

## 📌 Project Overview

The **ESP32 Fire Safety Gateway** is an IoT-based fire detection and environmental monitoring system developed using the ESP32 microcontroller, ESP-IDF framework (C), and FreeRTOS.

The system continuously monitors environmental parameters such as temperature, humidity, and atmospheric pressure while detecting flame conditions using a flame sensor.

Its primary safety feature is a **local fail-safe alarm mechanism**. Flame detection and buzzer activation are handled directly by the ESP32, allowing the alarm to operate independently of Wi-Fi, MQTT, or server availability.

In addition to local monitoring, the system integrates an MQTT-based IoT infrastructure using Mosquitto, Node-RED, InfluxDB, and Grafana. Telegram notifications provide remote alerts about fire events and gateway connectivity.

> ⚠️ **Safety Notice:** This is an educational prototype, not a certified fire alarm. Its flame sensor has limited detection capabilities. It must not replace certified smoke detectors, fire alarms, or building fire-protection systems.

## ✨ Key Features

- **Local Fire Detection:** Detects flame conditions and activates a buzzer through a relay without depending on internet connectivity.
- **Debounce and Hysteresis:** Requires two consecutive flame detections at 200 ms intervals and a 5-second absence period before clearing an alarm.
- **Touch-Based Alarm Silence:** Allows the user to silence the buzzer for two minutes while maintaining the active alert status.
- **Three-Level Alert System:** Supports OK, WARNING, and CRITICAL conditions.
- **Real-Time MQTT Communication:** Publishes sensor readings periodically and immediately when the alert level changes.
- **Gateway Offline Detection:** Uses MQTT Last Will and Testament (LWT) to report device disconnection.
- **Telegram Notifications:** Sends remote fire alerts, warning notifications, and gateway connectivity updates.
- **Live Dashboard:** Displays environmental readings and system status through Node-RED.
- **Historical Data Visualization:** Uses InfluxDB and Grafana for time-series monitoring.
- **Local TFT Display:** Displays sensor readings, Wi-Fi/MQTT connectivity, and fire-alert status.

---

## 🏗️ System Architecture

The architecture is divided into two major sections:

1. **Local Safety System:** Sensor monitoring, flame detection, and buzzer control handled directly by the ESP32.
2. **IoT Monitoring System:** MQTT communication, data processing, storage, visualization, and remote notifications.

### Architecture Diagram

```mermaid
flowchart TB
    subgraph Hardware["HARDWARE & SENSING"]
        DHT["DHT11<br/>Temperature & Humidity"]
        BMP["BMP280<br/>Atmospheric Pressure"]
        FLAME["Flame Sensor"]
        TOUCH["TTP223<br/>Touch Input"]
    end

    subgraph ESP["ESP32 FIRE SAFETY GATEWAY"]
        SAFE["Safety Task<br/>Flame Detection & Alert Logic"]
        SENSOR["Sensor Task"]
        DISPLAY["Display Task"]
        NETWORK["Network Task"]
        RELAY["Relay & Buzzer"]
        TFT["ST7735 TFT Display"]
    end

    DHT --> SENSOR
    BMP --> SENSOR
    FLAME --> SAFE
    TOUCH --> SAFE

    SAFE --> RELAY
    SAFE --> NETWORK
    SENSOR --> NETWORK
    SENSOR --> DISPLAY
    DISPLAY --> TFT

    NETWORK <-->|MQTT| BROKER["Mosquitto MQTT Broker"]

    subgraph SERVER["IOT SERVER INFRASTRUCTURE"]
        BROKER --> NR["Node-RED"]
        NR --> DB["InfluxDB"]
        DB --> GRAFANA["Grafana Dashboard"]
        NR --> DASH["Live Dashboard"]
        NR --> TELEGRAM["Telegram Bot"]
    end

    classDef hardware fill:#e8f1ff,stroke:#2878c8,color:#111;
    classDef safety fill:#ffe6e6,stroke:#d33,color:#111;
    classDef server fill:#e5f5e9,stroke:#29934b,color:#111;

    class DHT,BMP,FLAME,TOUCH hardware;
    class SAFE,RELAY safety;
    class BROKER,NR,DB,GRAFANA,DASH,TELEGRAM server;
```

**Important:** The local safety path operates independently of the network. MQTT and the server infrastructure are used for remote monitoring, historical analysis, and notifications.

---

## 📡 Hardware Implementation

### Hardware Components

| Component                   | Function                               |
| --------------------------- | -------------------------------------- |
| DOIT ESP32 DevKit V1        | Main microcontroller and Wi-Fi gateway |
| DHT11                       | Temperature and humidity measurement   |
| BMP280                      | Atmospheric pressure measurement       |
| Flame Sensor Module         | Flame detection                        |
| TTP223 Touch Module         | Alarm silence input                    |
| ST7735 TFT (128 × 160)      | Local monitoring display               |
| 1-Channel 5V Relay          | Buzzer switching                       |
| Active 5V Buzzer            | Audible alarm                          |
| Breadboard and Jumper Wires | Hardware interconnections              |

### Hardware Prototype



*Figure 1: ESP32-based fire detection and environmental monitoring hardware prototype.*

### GPIO Pin Configuration

| Hardware     | Pin  | ESP32 GPIO |
| ------------ | ---- | ---------: |
| DHT11        | DATA |     GPIO 4 |
| BMP280       | SDA  |    GPIO 21 |
| BMP280       | SCL  |    GPIO 22 |
| ST7735       | CS   |     GPIO 5 |
| ST7735       | RST  |    GPIO 17 |
| ST7735       | DC   |    GPIO 16 |
| ST7735       | MOSI |    GPIO 23 |
| ST7735       | SCK  |    GPIO 18 |
| Flame Sensor | DO   |    GPIO 27 |
| TTP223       | OUT  |    GPIO 32 |
| Relay        | IN   |    GPIO 25 |

**Power Connections**

- Sensors, TFT, and touch module: 3.3V.
- Relay module and active buzzer: 5V supply.
- All modules share a common ground.

Verify module voltage compatibility, relay isolation, and wiring before powering the circuit.

---

## 🖥️ Hardware Display

The ST7735 TFT provides local information about the environmental conditions and gateway status.



**Display information includes:**

- Temperature
- Humidity
- Atmospheric pressure
- Flame detection status
- Wi-Fi connectivity
- MQTT connectivity
- Current alert status

---

## ⚙️ Firmware Architecture – FreeRTOS

The firmware is developed using ESP-IDF in C with FreeRTOS multitasking.

The system uses four independent tasks with different priorities to separate safety operations, sensor acquisition, network communication, and display updates.

### FreeRTOS Task Configuration

| Task    |    Priority |    Period | Responsibility                                                          |
| ------- | ----------: | --------: | ----------------------------------------------------------------------- |
| Safety  | 5 (Highest) |    200 ms | Flame detection, debounce, hysteresis, relay control, and touch silence |
| Sensors |           4 | 2 seconds | DHT11 and BMP280 readings                                               |
| Network |           3 |    200 ms | Wi-Fi supervision, MQTT connection, and data publishing                 |
| Display |           2 |    500 ms | TFT rendering and SPI display updates                                   |

### Task Responsibilities

**1. Safety Task**

- Continuously monitors the flame sensor.
- Applies debounce and hysteresis logic.
- Determines the current alert level.
- Controls the relay and buzzer.
- Handles touch-based alarm silencing.
- Does not perform network operations.

**2. Sensor Task**

- Reads temperature and humidity from DHT11.
- Reads atmospheric pressure from BMP280.
- Updates shared sensor data.

**3. Network Task**

- Supervises Wi-Fi connectivity.
- Manages MQTT communication.
- Publishes readings every five seconds.
- Publishes immediately when the alert level changes.
- Uses Wi-Fi exponential backoff from 2 to 60 seconds.

**4. Display Task**

- Updates the TFT display.
- Renders sensor readings and alert information.
- Uses a RAM frame buffer and SPI DMA for display updates.

### Shared Data Synchronization

Shared sensor information is maintained in a common data structure protected using a FreeRTOS mutex.

The safety task receives the highest priority to prevent network delays from affecting local alarm processing.

---

## 🚨 Alert Management System

The system implements three alert levels.

| Alert Level  | Condition                  | Buzzer                                     | Notification                                      |
| ------------ | -------------------------- | ------------------------------------------ | ------------------------------------------------- |
| 0 – OK       | Normal operating condition | OFF                                        | Cleared notification when returning from an alert |
| 1 – WARNING  | Temperature above 35°C     | OFF                                        | On entering; repeated every 15 minutes            |
| 2 – CRITICAL | Flame confirmed            | ON unless silenced                         | Immediate; repeated every minute while active     |
| OFFLINE      | MQTT Last Will triggered   | Local safety operation remains independent | Offline and back-online notifications             |

### Alarm Silence Function

The TTP223 touch sensor allows the user to silence the buzzer for two minutes.

The silence operation does not clear the fire condition. The alert remains active in the monitoring system, and the buzzer automatically re-arms after the silence interval.

---

## 📶 Communication Protocols and Technologies

| Layer             | Technology           | Implementation                  |
| ----------------- | -------------------- | ------------------------------- |
| Microcontroller   | ESP32                | DOIT ESP32 DevKit V1            |
| Wireless          | Wi-Fi 802.11 b/g/n   | 2.4 GHz station mode            |
| Messaging         | MQTT 3.1.1           | ESP-IDF esp-mqtt                |
| MQTT Broker       | Eclipse Mosquitto    | TCP port 1883                   |
| Sensor Interface  | I2C                  | BMP280 at 0x76, 100 kHz         |
| Sensor Interface  | Single-wire          | Bit-banged DHT11                |
| Display Interface | SPI                  | ST7735, 20 MHz, SPI3            |
| Actuator          | GPIO                 | Relay-controlled active buzzer  |
| RTOS              | FreeRTOS             | Tasks, priorities, and mutex    |
| Notification      | Telegram Bot API     | HTTPS through Node-RED          |
| Database          | InfluxDB 2           | Time-series storage using Flux  |
| Automation        | Node-RED             | Data processing and alert logic |
| Visualization     | Grafana              | Historical monitoring           |
| Deployment        | Docker Compose       | Server-side services            |
| Development       | PlatformIO + ESP-IDF | C firmware development          |

---

## 📡 MQTT Communication

MQTT is used to transfer sensor readings and device status between the ESP32 gateway and the server.

### MQTT Topics

| MQTT Topic               | Direction      | Description                           |
| ------------------------ | -------------- | ------------------------------------- |
| `gateway/room1/readings` | ESP32 → Broker | Sensor readings and alert information |
| `gateway/room1/status`   | ESP32 → Broker | Gateway online/offline status         |

### Publishing Configuration

- Readings: QoS 0.
- Status: QoS 1, retained.
- Last Will: QoS 1, retained.
- Keepalive: 15 seconds.
- Publishing interval: 5 seconds.
- Immediate publishing: When alert level changes.

### Example MQTT JSON Payload

```json
{
  "temp": 27.4,
  "hum": 54.0,
  "pressure": 1012.0,
  "flame": 0,
  "level": 0,
  "silenced": 0,
  "rssi": -60
}
```

The ESP32 publishes its online status upon connection. If the device unexpectedly disconnects, the MQTT broker publishes the configured offline Last Will message.

---

## 📊 IoT Dashboard and Data Visualization

The system uses Node-RED, InfluxDB, and Grafana to provide real-time and historical monitoring.

### Node-RED Live Dashboard



*Figure 2: Live environmental monitoring dashboard.*

The dashboard displays:

- Temperature
- Humidity
- Atmospheric pressure
- Alert status
- Flame detection status

### Grafana Historical Dashboard



*Figure 3: Grafana visualization of environmental sensor readings and alert status.*

Grafana provides historical trends and time-series visualization using InfluxDB.

### Data Processing Workflow

1. ESP32 publishes JSON sensor data through MQTT.
2. Mosquitto receives the published messages.
3. Node-RED subscribes to MQTT topics.
4. Node-RED processes sensor readings and alert conditions.
5. InfluxDB stores environmental readings.
6. Grafana visualizes historical data.
7. Node-RED updates the live dashboard and handles Telegram notifications.

---

## 📱 Telegram Alert System

Telegram integration provides remote notifications when important events occur.



### Supported Notifications

- 🔴 Fire detected.
- ⚫ Gateway offline.
- 🟢 Gateway back online.
- ✅ Alert cleared.
- ⚠️ Temperature warning.

Telegram notifications are generated by Node-RED using the Telegram Bot API.

---

## 🛠️ Software Requirements

| Software           | Purpose                        |
| ------------------ | ------------------------------ |
| Visual Studio Code | Development environment        |
| PlatformIO IDE     | Firmware build and upload      |
| ESP-IDF            | Embedded development framework |
| Mosquitto          | MQTT broker                    |
| Node-RED           | Automation and dashboard       |
| InfluxDB 2         | Time-series database           |
| Grafana            | Data visualization             |
| Docker Compose     | Server deployment              |
| Telegram Bot API   | Remote notifications           |

---

## 🚀 Installation and Setup

### 1. Clone the Repository

```bash
git clone https://github.com/abhi98323/ESP32-Fire-Gateway-and-monitoring-system-using-IOT.git

cd ESP32-Fire-Gateway-and-monitoring-system-using-IOT
```

### 2. Firmware Configuration

1. Install Visual Studio Code.
2. Install the PlatformIO extension.
3. Open the project directory.
4. Configure Wi-Fi and MQTT credentials.
5. Copy `src/secrets.h.example` to `src/secrets.h`.
6. Configure the required network details.
7. Verify GPIO assignments and sensor connections.

**Important:** Never upload your real `secrets.h` file, Wi-Fi password, MQTT credentials, or Telegram bot token to a public repository.

### 3. Build and Upload Firmware

Build the firmware:

```bash
pio run -e esp32doit-devkit-v1
```

Upload the firmware:

```bash
pio run -e esp32doit-devkit-v1 -t upload
```

Open Serial Monitor:

```bash
pio device monitor -b 115200
```

### 4. Start the Server Infrastructure

Navigate to the server directory:

```bash
cd server
```

Start the services:

```bash
docker compose up -d
```

### Server Services

| Service   | Port | Purpose                  |
| --------- | ---: | ------------------------ |
| Mosquitto | 1883 | MQTT communication       |
| Node-RED  | 1880 | Automation and dashboard |
| InfluxDB  | 8086 | Sensor data storage      |
| Grafana   | 3000 | Historical visualization |

### 5. Configure Node-RED

Install the required Node-RED packages:

- `node-red-dashboard`
- `node-red-contrib-telegrambot`
- `node-red-contrib-influxdb`

Import the flow:

1. Open Node-RED.
2. Select Menu → Import.
3. Import `node-red/flows.json`.
4. Configure MQTT broker settings.
5. Configure the Telegram bot token and chat ID.
6. Configure InfluxDB connection details.
7. Deploy the flow.

### 6. Configure Grafana

1. Open Grafana.
2. Add an InfluxDB data source.
3. Select Flux as the query language.
4. Configure the InfluxDB URL, organization, bucket, and read token.
5. Create dashboard panels for temperature, humidity, pressure, and alert status.

Example Flux query:

```flux
from(bucket: "sensors")
  |> range(start: v.timeRangeStart, stop: v.timeRangeStop)
  |> filter(fn: (r) =>
      r._measurement == "readings" and
      r._field == "temp"
  )
```

---

## 🧪 Testing and Performance Evaluation

The following tests can be used to evaluate system functionality.

| Test Case             | Expected Result                        | Measured Result |
| --------------------- | -------------------------------------- | --------------- |
| Flame detection       | Local buzzer activation                | To be measured  |
| Flame alert           | Telegram notification                  | To be measured  |
| Wi-Fi disconnection   | Local alarm remains operational        | To be verified  |
| MQTT disconnection    | Local alarm remains operational        | To be verified  |
| Gateway disconnection | Offline notification through Last Will | To be measured  |
| Gateway reconnection  | Back-online notification               | To be verified  |
| Alert clearance       | Normal status notification             | To be verified  |

*Replace the measured results with actual experimental observations before publishing.*

---

## ⚠️ Limitations

- The flame sensor module is prototype-grade and has limited detection range.
- DHT11 provides relatively low measurement accuracy.
- MQTT communication is configured without TLS or authentication in the current setup.
- Sensor readings are not buffered when the MQTT broker is unavailable.
- Telegram notifications depend on network connectivity.
- The system is not certified for life-safety applications.

## 🔮 Future Enhancements

- MQTT authentication and TLS encryption.
- OTA firmware updates.
- Local data buffering using LittleFS.
- Sensor calibration and improved measurement accuracy.
- Additional environmental and smoke sensors.
- Improved alert logging and notification management.
- Enhanced dashboard analytics and system diagnostics.

---

## 📂 Repository Structure

```text
ESP32-Fire-Gateway-and-monitoring-system-using-IOT/
│
├── src/
│   ├── main.c
│   ├── config.h
│   ├── secrets.h.example
│   ├── dht11.c
│   ├── dht11.h
│   ├── bmp280.c
│   ├── bmp280.h
│   ├── st7735.c
│   └── st7735.h
│
├── include/
├── lib/
├── test/
│
├── server/
│   ├── docker-compose.yml
│   └── mosquitto/
│       └── config/
│           └── mosquitto.conf
│
├── node-red/
│   └── flows.json
│
├── docs/
│   └── images/
│       ├── wiring.jpg
│       ├── tft-alert.jpg
│       ├── telegram.png
│       ├── dashboard.png
│       └── grafana.png
│
├── platformio.ini
├── CMakeLists.txt
├── sdkconfig.defaults
├── .gitignore
├── LICENSE
└── README.md
```

---

## 👨‍💻 Author

**Abhishek Shete**

ESP32 | Embedded Systems | IoT | FreeRTOS | MQTT

**Project:** ESP32 Fire Safety Gateway

**Repository:** [ESP32-Fire-Gateway-and-monitoring-system-using-IOT](https://github.com/abhi98323/ESP32-Fire-Gateway-and-monitoring-system-using-IOT)

---

## 📜 License

This project is licensed under the **MIT License**. See the [LICENSE](LICENSE) file for details.

---

\<p align="center">
&#x20; \<strong>ESP32 Fire Safety Gateway\</strong>\<br/>
&#x20; Intelligent Monitoring • Local Safety • Remote Notifications
\</p>
