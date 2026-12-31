# SmartGuard — Nexus Hackathon IoT Intrusion Detection System

SmartGuard is an intelligent, low-cost home security solution built on the **ESP32 microcontroller** for the **Nexus Hackathon**. It uses a Passive Infrared (PIR) sensor to detect unauthorized human movement and immediately dispatches real-time alerts to the homeowner via a Telegram bot.

Our goal was to demonstrate how affordable embedded hardware can be paired with cloud messaging to create a reliable, real-time security system.

##  Key Features
- **PIR Motion Detection:** Interrupt-driven sensing for efficient event handling.
- **Instant Telegram Alerts:** Real-time notifications with secure HTTPS/TLS communication.
- **WiFiManager Provisioning:** No hardcoded Wi-Fi credentials; dynamic network setup.
- **Remote Control:** Arm and disarm the system via Telegram (`/on` and `/off`).
- **Local Alarm:** Built-in buzzer for audible deterrence.
- **Low-Power Architecture:** Lightweight ISR keeps the main loop responsive.

##  Hardware Requirements
- ESP32 Development Board
- PIR Motion Sensor
- Active Buzzer
- Wi-Fi Network

##  Software Dependencies
- `WiFiManager`
- `UniversalTelegramBot`
- `WiFiClientSecure`
- `ArduinoJson`

## ⚙️ How It Works
1. **Provisioning:** On startup, SmartGuard connects to a saved Wi-Fi network. If unavailable, it spawns a temporary AP (`SmartGuard-Setup`) for configuration.
2. **Security:** The ESP32 syncs time via NTP and validates Telegram’s root SSL certificate for a secure HTTPS connection.
3. **Authentication:** Send `/start` to the bot to authorize and bind your Chat ID.
4. **Arming/Disarming:** Use `/on` to enable detection and `/off` to disable it.
5. **Detection:** When armed, the PIR sensor triggers a hardware interrupt on motion. The ISR sets a task flag, and the main loop handles the alert safely.
6. **Response:** The system sends a Telegram alert and sounds the buzzer.

##  Architecture Overview
- **Wi-Fi Management:** Connection and fallback portal.
- **Telegram Interface:** Command parsing and alert dispatch.
- **Interrupt Handler:** Motion event capture.
- **Intrusion Task:** Notification and alarm routine.

##  Applications
- Residential homes
- Offices and small businesses
- Laboratories
- Warehouses
- Remote monitoring

##  Future Enhancements
- ESP32-CAM image capture on intrusion
- Cloud dashboard and event logging
- Multi-user authorization
- Battery backup monitoring
- Dedicated mobile app

## 👥 Nexus Hackathon Team
Built as part of the Nexus Hackathon project.
