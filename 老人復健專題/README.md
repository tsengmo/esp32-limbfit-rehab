# 老人復健專題：ESP32 四肢壓力感測與肌力訓練系統

本專案適用於 **Antigravity AI Agent Workspace**。專案內包含完整 ESP32 韌體程式碼、硬體腳位對照表、MQTT 數據協定與重開機防護架構說明，方便 AI Agent 進行專案分析、程式碼擴充與除錯。

---

## 專案架構概覽 (System Overview)

本系統專為老人肢體復健訓練設計，長者坐在椅凳上，雙手與雙腳各對應一個 10kg HX711 壓力感測器與 PWM 調光 LED 燈。當長者施加壓力時，相應部位的 LED 會隨施力大小漸亮至全亮，並透過 WiFi/MQTT 將即時力量數據、門檻事件與電池狀態傳送給上位機（遊戲機台/後端伺服器）。

```
+-----------------------------------------------------------------------+
|                            ESP32 主控板                                |
|                                                                       |
|  [GPIO 4  (SCK)] ----> 共用時脈脈衝 (4x HX711)                          |
|  [GPIO 16 (DT0)] <---- 左手 (LH) HX711   ----> [GPIO 25] PWM LED (LH)  |
|  [GPIO 15 (DT1)] <---- 右手 (RH) HX711   ----> [GPIO 26] PWM LED (RH)  |
|  [GPIO 18 (DT2)] <---- 左腳 (LF) HX711   ----> [GPIO 27] PWM LED (LF)  |
|  [GPIO 17 (DT3)] <---- 右腳 (RF) HX711   ----> [GPIO 33] PWM LED (RF)  |
|                                                                       |
|  [GPIO 32 (ADC)] <---- 100k+100k 分壓量測 18650 電池電壓                 |
|  [WiFi / MQTT]   ----> 發布力量數據、階段事件、電池電量至 EMQX Broker    |
+-----------------------------------------------------------------------+
```

---

## 硬體腳位對照表 (Hardware Pin Mapping)

| 模組 / 元件 | 腳位名稱 | ESP32 GPIO 腳位 | 功能說明 |
| :--- | :--- | :--- | :--- |
| **HX711 SCK** | Shared SCK | **GPIO 4** | 4 路 HX711 模組共用時脈腳位 |
| **LH HX711 (左手)** | DT | **GPIO 16** | 讀取左手感測器 24-bit 數據 |
| **RH HX711 (右手)** | DT | **GPIO 15** | 讀取右手感測器 24-bit 數據 |
| **LF HX711 (左腳)** | DT | **GPIO 18** | 讀取左腳感測器 24-bit 數據 |
| **RF HX711 (右腳)** | DT | **GPIO 17** | 讀取右腳感測器 24-bit 數據 |
| **LH LED (左手)** | Anode (+) | **GPIO 25** | LEDC PWM 漸亮控制 |
| **RH LED (右手)** | Anode (+) | **GPIO 26** | LEDC PWM 漸亮控制 |
| **LF LED (左腳)** | Anode (+) | **GPIO 27** | LEDC PWM 漸亮控制 |
| **RF LED (右腳)** | Anode (+) | **GPIO 33** | LEDC PWM 漸亮控制 |
| **電池偵測** | Battery ADC | **GPIO 32** | 100k:100k 分壓電阻 (最大 6.6V 轉 3.3V) |

---

## 關鍵硬體與軟體重開機防護機制 (Brownout & WDT Solution)

針對 ESP32 連接 WiFi 瞬間因功耗突波造成 **重複開機 (BROWNOUT Reset)** 與 **看門狗逾時 (WDT Timeout)** 的問題，程式中採用以下關鍵技術：

1. **延遲 WiFi 安全啟動 (Delayed Boot)**：
   - setup() 中先執行 LED 開機三閃提醒、電池電量檢測與 HX711 自動歸零 (Tare)，將 WiFi 啟動延後 1500ms。
   - 降低發射功率 (`WiFi.setTxPower(WIFI_POWER_8_5dBm)`) 並關閉 WiFi 睡眠 (`WiFi.setSleep(false)`)，消除電壓抖動。
2. **非阻塞式 24-Bit 脈衝讀取與 Tare 逾時**：
   - 寫入自定義 `readHx24Bit()` 與 `anyHxReady()` 邏輯，單次 Tare 等待設定 150ms 逾時限制。若硬體鬆脫不致卡死 loop() 或引發 WDT 中斷。
3. **ESP32 Arduino Core 跨版本相容 (v2.x & v3.x)**：
   - 使用條件編譯 `#if ESP_ARDUINO_VERSION_MAJOR >= 3` 自動匹配 `ledcAttach` (Core 3.x) 與 `ledcSetup`/`ledcAttachPin` (Core 2.x)。

---

## MQTT 數據協定 (MQTT Topic Specification)

- **Broker**: `broker.emqx.io:1883` (預設)
- **Topis**:
  - `DL/limbfit/force` (發布): 每 200ms 發布四肢力量百分比 JSON，例如 `{"LH":30,"RH":0,"LF":75,"RF":10}`
  - `DL/limbfit/event` (發布): 當施力超越 0.5kg/1.0kg/1.5kg 門檻時發布字串 (如 `LH1`, `RH2`, `RF3`)
  - `DL/limbfit/status` (發布): 保留訊息，報告在線與電池，例如 `{"online":1,"bat":85,"mv":3950}`
  - `DL/limbfit/cmd` (訂閱): 接收遠端指令，傳送 `"tare"` 可觸發現場遠端歸零。

---

## Antigravity Agent 指引 (Instructions for AI Agents)

當你在 Antigravity 專案中存取本檔案時，可以依據以下指引回應或延伸功能：

1. **參數修改與校準**：
   - 若要修改各通道校準參數，請直接編輯 `config.h` 裡面的 `COUNTS_PER_KG[4]`。
   - 若要調整三段門檻公斤數，編輯 `LEVEL_KG[3]` 與 `FULL_KG`。
2. **測試 mode (純離線)**：
   - 將 `config.h` 中 `#define USE_WIFI 1` 改為 `0` 即可完全關閉網路，純測試本地端 HX711 讀取與 LED 燈光效果。
3. **新增復健小遊戲邏輯**：
   - Agent 可於 `loop()` 中加入「指定肢體打地鼠遊戲」（例如：系統隨機閃爍左手 LED，長者按壓左手感測器達標後發出 MQTT 成功訊號）。

---

*專案檔名目錄結構：*
- `ESP32_LimbFit.ino`: 主程式 (setup & loop)
- `config.h`: 硬體腳位與全域設定檔
- `README.md`: 專案說明與 Agent Context 檔
