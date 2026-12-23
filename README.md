# 老人復健遊戲機台

老人四肢復健訓練機台：4 路 HX711 壓力感測（手／腳）+ 4 路 PWM LED 漸亮 + WiFi/MQTT 數據發布。
長者施力時對應部位的 LED 隨施力大小漸亮，並透過 MQTT 將力量數據、門檻事件與電池狀態傳送給上位機。
硬體：ESP32、4× HX711（10kg）、18650 電池（100k+100k 分壓量測，GPIO 32）。
設定在 `config.h`（WiFi/MQTT、腳位、門檻）。

Wi-Fi 名稱與密碼已改為 `YOUR_WIFI_SSID` / `YOUR_WIFI_PASSWORD` 預留位置，燒錄前請自行填入。

## 使用方式

1. 用 Arduino IDE 開啟對應資料夾內的 `.ino` 檔。
2. 開發板選 ESP32 Dev Module，選對 COM 埠後上傳燒錄。
3. 需要 Wi-Fi／MQTT 的版本，燒錄前先把程式中的 `YOUR_WIFI_SSID` / `YOUR_WIFI_PASSWORD` 改成自己的網路資訊（請勿把真實帳密提交到公開 repo）。
4. 開啟序列埠監控視窗確認感測器輸出與連線狀態。
