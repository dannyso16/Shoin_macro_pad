#define USE_NIMBLE

#include <Arduino.h>
#include <NimBLEDevice.h> // 必ずBleKeyboard.hより先に書く
#include <BleKeyboard.h>
// #include "esp_bt.h"

// ボタンを接続するGPIOピン
#define BUTTON_PIN 4

// BleKeyboard(deviceName, manufacturer, batteryLevel)
BleKeyboard bleKeyboard("ESP32-C3 1-Key", "Shoin", 100);

void setup() {
  // シリアル通信を開始
  Serial.begin(115200);

  // ボタンピンを入力プルアップモードに設定
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  // BLEキーボードを開始
  Serial.println("Starting BLE keyboard...");
  bleKeyboard.begin();

  // --- BLE送信出力の調整 ---
  // 接続安定化のため、BLEの送信出力を下げる
  // ESP_PWR_LVL_N12 (-12dBm) から ESP_PWR_LVL_P9 (9dBm) まで設定可能
  // ここでは 6dBm に設定
  // esp_ble_tx_power_set(ESP_BLE_PWR_TYPE_DEFAULT, ESP_PWR_LVL_P6);
  Serial.println("BLE Tx Power set to -6dBm");

  Serial.println("Waiting for connection...");
}

void loop() {
  // BLEキーボードが接続されている場合のみ処理を実行
  if (bleKeyboard.isConnected()) {
    // ボタンが押されたか（ピンがLOWになったか）をチェック
    if (digitalRead(BUTTON_PIN) == LOW) {
      Serial.println("Button pressed. Sending keystroke: a");
      bleKeyboard.print("a");
      
      // チャタリング防止と連続送信防止のための短い待機
      // ボタンを押し続けても、約0.5秒に1回だけ送信される
      delay(500);
    }
  } else {
    // 未接続時は何もしない（接続待機）
  }
}
