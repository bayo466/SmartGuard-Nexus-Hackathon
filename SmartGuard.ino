/*
  SmartGuard - IoT Home Intrusion Detection System
  Developed for the Nexus Hackathon
  Hardware: ESP32, PIR Motion Sensor, Active Buzzer
  Features: Interrupt-driven motion detection, Telegram bot alerts, WiFiManager provisioning
*/

#include <WiFi.h>
#include <WiFiManager.h>
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>
#include <ArduinoJson.h>

// --- Configuration ---
#define BOT_TOKEN "YOUR_TELEGRAM_BOT_TOKEN_HERE" // Replace with your token
const uint8_t PIR_PIN = 13;
const uint8_t BUZZER_PIN = 23;

String authorizedChatID = "";

// --- Globals ---
WiFiClientSecure secureClient;
UniversalTelegramBot telegramBot(BOT_TOKEN, secureClient);

volatile uint8_t pendingTask = 0;
volatile uint16_t motionEvents = 0;

// --- Interrupt Service Routine ---
void IRAM_ATTR motionISR() {
  pendingTask = 1;
  motionEvents++;
}

// --- Task Functions ---
void handleIntrusion() {
  telegramBot.sendMessage(authorizedChatID, 
    " *ALERT: Intrusion Detected!* Please check your property immediately.", "Markdown");
  Serial.println("Intrusion alert dispatched to Telegram.");
  
  digitalWrite(BUZZER_PIN, HIGH);
  delay(1000);
  digitalWrite(BUZZER_PIN, LOW);
}

void idleTask() {}

// Array of function pointers for task scheduling
void (*taskDispatch[2])(void);

void setup() {
  Serial.begin(115200);
  Serial.println("\n[SmartGuard] Booting up...");

  pinMode(PIR_PIN, INPUT_PULLUP);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  // WiFiManager provisioning (no hardcoded credentials)
  WiFiManager wifiManager;
  if (!wifiManager.autoConnect("SmartGuard-Setup")) {
    Serial.println("WiFi auto-connect failed. Retrying for 60 seconds...");
    unsigned long startTime = millis();
    while ((millis() - startTime) < 60000) {
      delay(100);
      if (WiFi.status() == WL_CONNECTED) break;
    }
    if (WiFi.status() != WL_CONNECTED) {
      Serial.println("Unable to connect. Rebooting ESP32...");
      ESP.restart();
    }
  }

  // Secure TLS connection to Telegram API
  secureClient.setCACert(TELEGRAM_CERTIFICATE_ROOT);

  // Synchronize time via NTP for SSL certificate validation
  Serial.print("Syncing time via NTP");
  configTime(0, 0, "pool.ntp.org");
  time_t now = time(nullptr);
  while (now < 24 * 3600) {
    Serial.print(".");
    delay(100);
    now = time(nullptr);
  }
  Serial.println("\nTime synchronized.");

  // Map tasks to function pointers
  taskDispatch[0] = idleTask;
  taskDispatch[1] = handleIntrusion;
}

void loop() {
  delay(100);

  static bool authenticated = false;
  int newMessages = telegramBot.getUpdates(telegramBot.last_message_received + 1);

  if (newMessages) {
    for (uint8_t i = 0; i < newMessages; i++) {
      String chatId = telegramBot.messages[i].chat_id.c_str();
      const char* text = telegramBot.messages[i].text.c_str();

      if (strcmp(text, "/start") == 0 && !authenticated) {
        authorizedChatID = chatId;
        telegramBot.sendMessage(authorizedChatID, 
          "*SmartGuard Online *\nSend /on to arm or /off to disarm.", "Markdown");
        attachInterrupt(digitalPinToInterrupt(PIR_PIN), motionISR, FALLING);
        authenticated = true;
      }
      else if (strcmp(text, "/on") == 0 && chatId == authorizedChatID) {
        telegramBot.sendMessage(authorizedChatID, 
          " *System Armed.* Monitoring for motion.", "Markdown");
        attachInterrupt(digitalPinToInterrupt(PIR_PIN), motionISR, FALLING);
      }
      else if (strcmp(text, "/off") == 0 && chatId == authorizedChatID) {
        telegramBot.sendMessage(authorizedChatID, 
          " *System Disarmed.* Monitoring stopped.", "Markdown");
        detachInterrupt(digitalPinToInterrupt(PIR_PIN));
        pendingTask = 0;
      }
    }
  }

  // Execute pending task
  taskDispatch[pendingTask]();
  pendingTask = 0;

  Serial.printf("\n[Loop] Motion events: %d | Pending task: %d\n", motionEvents, pendingTask);
}
