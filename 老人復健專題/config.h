#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>

// ================= 除錯與功能開關 =================
#define USE_WIFI 1                     // 1 = 啟用 WiFi/MQTT；0 = 僅測本地（LED、HX711、電池）
const uint32_t WIFI_START_DELAY_MS = 1500; // 延遲啟動 WiFi 避免電流突波

// ================= WiFi & MQTT 設定 =================
const char* WIFI_SSID = "YOUR_WIFI_SSID";
const char* WIFI_PASS = "YOUR_WIFI_PASSWORD";

const char* MQTT_HOST = "broker.emqx.io";
const uint16_t MQTT_PORT = 1883;
const char* TOPIC_EVENT  = "DL/limbfit/event";
const char* TOPIC_FORCE  = "DL/limbfit/force";
const char* TOPIC_STATUS = "DL/limbfit/status";
const char* TOPIC_CMD    = "DL/limbfit/cmd";

// ================= 腳位設定 (Pin Definitions) =================
const int PIN_BAT = 32;                // 電池分壓量測 (100k + 100k)
const int PIN_HX_SCK = 4;              // 四路 HX711 共用 SCK 時脈腳
const int PIN_HX_DT[4]   = {16, 15, 18, 17};   // 0=LH(左手), 1=RH(右手), 2=LF(左腳), 3=RF(右腳)
const int PIN_LED[4]     = {25, 26, 27, 33};   // 四肢 PWM 獨立 LED
const char* LIMB_NAME[4] = {"LH", "RH", "LF", "RF"};

// ================= 力量與門檻參數 =================
// HX711 校準係數 (Counts per KG)
float COUNTS_PER_KG[4] = {215000.f, 215000.f, 215000.f, 215000.f};
const float FULL_KG = 6.0f;           // 滿載預設公斤數 (對應 LED 最大亮度)
const float LEVEL_KG[3] = {0.5f, 1.0f, 1.5f}; // 三段訓練門檻 (0.5kg, 1.0kg, 1.5kg)
const float RELEASE_KG = 0.2f;        // 釋放門檻 (低於 0.2kg 視為放開)
const uint32_t EVENT_MIN_GAP_MS = 150; // 事件最小觸發間隔 (ms)

// ================= PWM LEDC 設定 =================
const double LEDC_FREQ = 5000.0;       // PWM 頻率 5kHz
const int LEDC_RESOLUTION = 8;         // PWM 解析度 8-bit (0-255)

#endif // CONFIG_H
