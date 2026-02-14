# ESP32-C3 SuperMiniを使った1キー・ワイヤレスキーボード

このプロジェクトは、ESP32-C3 SuperMiniを使用して、シンプルな1ボタンのワイヤレス（BLE）キーボードを作成します。ボタンが押されると、ペアリングされたデバイスに事前に定義されたキーストロークをBluetooth経由で送信します。また、シリアルモニターに確認メッセージを出力するため、テストやデバッグが簡単に行えます。

## 必要なハードウェア

*   1 x [ESP32-C3 SuperMini](https://done.land/components/microcontroller/families/esp/esp32/developmentboards/esp32-c3/c3supermini/)
*   1 x モーメンタリスイッチ（押しボタンスイッチ）
*   接続用のワイヤー

## 接続

下記のようにボタンスイッチをESP32-C3 SuperMiniに接続します。

*   ボタンの片方の足 -> **GPIO4**
*   ボタンのもう片方の足 -> **GND**

GPIO4の内蔵プルアップ抵抗を使用するため、外付けの抵抗は不要です。

## セットアップと設定

このプロジェクトはPlatformIOでの使用を想定しています。

1.  **PlatformIOの設定:** `platformio.ini` ファイルでESP32-C3向けの設定を行います。重要な設定は以下の通りです。
    ```ini
    [env:esp32-c3-devkitm-1]
    platform = espressif32
    board = esp32-c3-devkitm-1
    framework = arduino
    ```

2.  **ライブラリ:** このプロジェクトでは `ESP32 BLE Keyboard` ライブラリが必要です。`platformio.ini` の `lib_deps` に追加します。
    ```ini
    lib_deps =
        T-vK/ESP32 BLE Keyboard
    ```

## ビルド（コンパイル）

PlatformIOの実行パスが通っていない環境の場合、以下のフルパスでコマンドを実行してビルドします。

```bash
C:\Users\osato\.platformio\penv\Scripts\platformio.exe run
```

## トラブルシューティング

### 書き込みエラー `Could not open COM...` が発生する場合

ファームウェアの書き込み（アップロード）時に、下記のようなエラーが発生することがあります。

```
A fatal error occurred: Could not open COM4, the port is busy or doesn't exist.
```

これは、ESP32-C3が自動的に書き込みモード（ブートローダーモード）に移行できなかった場合に発生します。その際は、以下の手順で手動で書き込みモードにしてください。

1.  ESP32-C3ボードの **「BOOT」ボタンを押し続けます。**
2.  「BOOT」ボタンを押したまま、**「RESET」（または「EN」）ボタンを一度だけ押して離します。**
3.  「RESET」ボタンを離した後、**「BOOT」ボタンを離します。**

この操作の後、再度書き込みを実行すると成功するはずです。

## 使い方


1.  ファームウェアをESP32-C3 SuperMiniに書き込みます。
2.  シリアルモニターを開き、デバッグメッセージを確認します。ボードが接続を待機していることが表示されます。
3.  お使いのPCやモバイルデバイスで、「ESP32 BLE Keyboard」という名前の新しいBluetoothデバイスを検索し、ペアリングします。
4.  接続後、ボタンを押すたびに、ペアリングされたデバイスにキーストロークが送信されます。
5.  同時に、「ボタンが押されました。キーストロークを送信します...」といった内容のメッセージがシリアルモニターに出力されます。
