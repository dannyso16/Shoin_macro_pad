# ESP32-C3 SuperMini 1ボタン無線キーボード開発記録

> ありがとうございます！無事に動いて、文字が飛んだ瞬間は最高に気持ちいいですよね。その「試行錯誤の軌跡」こそが、同じ罠にハマる未来の自分や仲間を救う宝物になります。

今回のハードウェア（ESP32-C3 SuperMini）特有のクセと、ライブラリの世代交代による混乱をまとめたトラブルシューティング記録です。

---

## 1. ターゲットデバイス

*   **開発ボード:** ESP32-C3 SuperMini
*   **特徴:** 超小型だが、アンテナ周りの設計に起因する電波干渉や、シングルコアによるリソース制約がある。

---

## 2. 遭遇したトラブルと解決策

### トラブル①：ペアリングの失敗（SMPエラー）

*   **現象:** シリアルモニタに `smp_calculate_link_key... failed` や `Device not found` が頻出。
*   **原因:**
    *   最新の Arduino ESP32 Core (v3.0.x) のセキュリティ仕様が、ライブラリの想定と食い違っていた。
    *   標準のBluetoothスタック（Bluedroid）が重すぎて、C3の処理が追いつかずパケットが化けていた。
*   **解決策:**
    *   Platform バージョンを `6.6.0` (Core v2.0.x相当) に下げて固定。
    *   軽量な NimBLE スタックへ切り替え。

### トラブル②：ビルドエラー（継承・型の不一致）

*   **現象:** `marked 'override', but does not override` や `expected class-name` と怒られる。
*   **原因:**
    *   NimBLE-Arduino の最新版 (v2.x) で関数の引数が変更され、キーボードライブラリ側と不整合が起きていた。
    *   標準BLEライブラリとNimBLEが同時に読み込まれ、定義が衝突していた。
*   **解決策:**
    *   NimBLE-Arduino のバージョンを `1.4.1` に厳密に固定。
    *   `lib_ignore = BLE` を設定し、標準ライブラリを強制除外。

### トラブル③：PlatformIO の構文エラー

*   **現象:** `SemanticVersionError: Invalid simple block` が発生。
*   **原因:** `lib_deps` 内のバージョン指定記法がパーサーに誤解された。
*   **解決策:** `@` の前後にスペースを入れるか、依存関係の解析モードを `deep+` に設定。

---

## 3. 最終的な黄金構成（Final Configuration）

### `platformio.ini`

```ini
[env:esp32-c3-devkitm-1]
platform = espressif32@6.6.0
board = esp32-c3-devkitm-1
framework = arduino
lib_deps = 
    T-vK/ESP32 BLE Keyboard @ 0.3.2　;  2026/02/14時点最新
    h2zero/NimBLE-Arduino @ 1.4.1 ; バージョンを 1.4.1 に厳密に固定（2.x系を使わせない）
monitor_speed = 115200
build_flags =
    -D ARDUINO_USB_MODE=1
    -D ARDUINO_USB_CDC_ON_BOOT=1
    -D USE_NIMBLE
lib_ignore = 
    BLE ; ← これを追加。標準BLEライブラリを無視（衝突回避）
```

### `main.cpp` (抜粋)

```cpp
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
  // 接続安定化のため、BLEの送信出力を下げる　←不要だった。
  // esp_ble_tx_power_set(ESP_BLE_PWR_TYPE_DEFAULT, ESP_PWR_LVL_P6);
  //Serial.println("BLE Tx Power set to -6dBm");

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

```

---

## 4. 安定稼働のための教訓

*   **キャッシュは敵:** 設定を変えたら `.pio` フォルダを消してフルクリーンする。
*   **PC側の記憶を疑う:** 接続に失敗した際は、必ずOS側のBluetooth設定から「デバイスの削除」を毎回行う。
*   **アンテナの限界:** これでも不安定なら、物理的に31mmのワイヤーをアンテナ端子に増設する（1/4波長アンテナ）。
