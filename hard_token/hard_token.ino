#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <WiFi.h>
#include <NTPClient.h>
#include <WiFiUdp.h>
#include <CryptoLegacy.h>
#include <SHA1.h>

// Wi-Fi 設定（自分の環境に合わせて変更）
const char* ssid = "ATYLAB";
const char* password = "2580492610240";

// NTP 設定
WiFiUDP ntpUDP;
NTPClient timeClient(ntpUDP, "ntp.nict.jp", 0, 60000);  // JST (UTC+9)

// LCD 設定 (I2C アドレス 0x27 の場合)
LiquidCrystal_I2C lcd(0x27, 16, 2);

// TOTP 設定
const char *fixToken = "MU2TANTCHE2TCM3GHA3GEZRQMJSGEMBWGI3DCMTDGFSWMYTEGM3TMYLDGU2DSNDD";
const int TIME_STEP = 30;

/**
 * Base32 デコード関数
 */
void base32_decode(const char *encoded, uint8_t *decoded) {
    const char *base32_alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZ234567";
    int decodedIndex = 0;
    uint8_t buffer = 0;
    int bufferBitCount = 0;
    
    for (int i = 0; encoded[i] != '\0'; i++) {
        char *position = strchr(base32_alphabet, toupper(encoded[i]));
        if (position != NULL) {
            uint8_t value = position - base32_alphabet;
            buffer = (buffer << 5) | value;
            bufferBitCount += 5;

            if (bufferBitCount >= 8) {
                decoded[decodedIndex++] = (buffer >> (bufferBitCount - 8)) & 0xFF;
                bufferBitCount -= 8;
            }
        }
    }
}

/**
 * HMAC-SHA1 を計算する（手書き実装）
 */
void hmac_sha1(const uint8_t *key, size_t key_len, const uint8_t *data, size_t data_len, uint8_t *output) {
    SHA1 sha1;
    uint8_t key_pad[64];  // 64バイトのキーを処理するためのバッファ

    memset(key_pad, 0, 64);
    if (key_len > 64) {
        SHA1 temp;
        temp.update(key, key_len);
        temp.finalize(key_pad, SHA1::HASH_SIZE);  // finalize() メソッドでハッシュを取得
    } else {
        memcpy(key_pad, key, key_len);
    }

    uint8_t o_key_pad[64], i_key_pad[64];
    for (int i = 0; i < 64; i++) {
        o_key_pad[i] = key_pad[i] ^ 0x5C;
        i_key_pad[i] = key_pad[i] ^ 0x36;
    }

    sha1.reset();
    sha1.update(i_key_pad, 64);
    sha1.update(data, data_len);
    uint8_t inner_hash[SHA1::HASH_SIZE];
    sha1.finalize(inner_hash, SHA1::HASH_SIZE);  // finalize() メソッドでハッシュを取得

    sha1.reset();
    sha1.update(o_key_pad, 64);
    sha1.update(inner_hash, SHA1::HASH_SIZE);
    sha1.finalize(output, SHA1::HASH_SIZE);  // finalize() メソッドでハッシュを取得
}

/**
 * 動的トランケーション
 */
int dynamic_truncate(const uint8_t *digest) {
    int offset = digest[19] & 0x0F;
    int binary = ((digest[offset] & 0x7F) << 24) |
                 ((digest[offset + 1] & 0xFF) << 16) |
                 ((digest[offset + 2] & 0xFF) << 8) |
                 (digest[offset + 3] & 0xFF);
    return binary;
}

/**
 * HOTP を計算する
 */
String generate_hotp(const uint8_t *seed, size_t seedLen, const uint8_t *counter) {
    uint8_t digest[20];
    hmac_sha1(seed, seedLen, counter, 8, digest);
    int otp = dynamic_truncate(digest) % 1000000;
    char otpStr[7];
    snprintf(otpStr, sizeof(otpStr), "%06d", otp);
    return String(otpStr);
}

/**
 * 64 ビット整数をビッグエンディアンのバイト列に変換
 */
void int64_to_bytes_in_big_endian(uint64_t number, uint8_t *bytes) {
    for (int i = 7; i >= 0; i--) {
        bytes[i] = number & 0xFF;
        number >>= 8;
    }
}

/**
 * TOTP を計算する
 */
String generate_totp(const uint8_t *seed, size_t seedLen, int steps) {
    uint8_t stepsBytes[8];
    int64_to_bytes_in_big_endian(steps, stepsBytes);
    return generate_hotp(seed, seedLen, stepsBytes);
}

void setup() {
    Serial.begin(115200);
    delay(1000);

    // LCD 初期化
    lcd.init();
    lcd.backlight();
    lcd.setCursor(0, 0);
    lcd.print("Connecting...");

    // Wi-Fi 接続
    WiFi.begin(ssid, password);
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }
    Serial.println("\nWiFi Connected!");
    
    // NTP 初期化
    timeClient.begin();
    timeClient.update();

    // LCD に Wi-Fi 接続完了を表示
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("WiFi Connected!");
    delay(1000);
    lcd.clear();
}

void loop() {
    timeClient.update();
    time_t currentTime = timeClient.getEpochTime(); // time_t 型に変更
    int steps = currentTime / TIME_STEP;

    // 時刻を UNIX 時間から年、月、日、時間に変換
    struct tm timeinfo;
    localtime_r(&currentTime, &timeinfo); // 型を一致させる

    int year = timeinfo.tm_year + 1900;  // tm_year は 1900 年からの経過年数
    int month = timeinfo.tm_mon + 1;     // tm_mon は 0 から始まるので +1
    int day = timeinfo.tm_mday;
    int hour = timeinfo.tm_hour + 9;
    int minute = timeinfo.tm_min;
    int second = timeinfo.tm_sec;

    // ゼロ埋めした日付と時刻を作成
    char dateTime[15];
    snprintf(dateTime, sizeof(dateTime), "%04d%02d%02d%02d%02d%02d", year, month, day, hour, minute, second);

    // LCD に日本時間（JST）を表示
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(dateTime);  // YYYYMMDDHHIISS形式の日時を表示

    // TOTP 計算
    uint8_t seed[32]; // Base32デコードされたシードを入れる
    base32_decode(fixToken, seed); // Base32デコード
    String totp = generate_totp(seed, sizeof(seed), steps);

    // LCD に TOTP を表示
    lcd.setCursor(0, 1);
    lcd.print(totp); // TOTPコードを表示

    Serial.print("TOTP: ");
    Serial.println(totp);

    // 次の TOTP までの残り時間を表示
    int remainingTime = TIME_STEP - (currentTime % TIME_STEP);
    
    // 残り時間が10秒になったらLチカを高速に
    if (remainingTime == 10) {
        // 高速Lチカ
        for (int i = 0; i < 10; i++) {
            digitalWrite(LED_BUILTIN, HIGH);  // LED ON
            delay(100);  // 100ミリ秒待機
            digitalWrite(LED_BUILTIN, LOW);   // LED OFF
            delay(100);  // 100ミリ秒待機
        }
    } else {
        // 通常のLチカ
        digitalWrite(LED_BUILTIN, HIGH);  // LED ON
        delay(500);                       // 500ミリ秒待つ
        digitalWrite(LED_BUILTIN, LOW);   // LED OFF
        delay(500);                       // 500ミリ秒待つ
    }

    // TOTP更新10秒前にメッセージ表示
    if (remainingTime == 10) {
        lcd.setCursor(0, 1);
        lcd.print("rannpuwo  ");  // "rannpuwo" を表示
    }

    // 残り時間を表示
    for (int i = remainingTime; i > 0; i--) {
        char timeStr[3];  // 2桁の数字を格納するための配列
        snprintf(timeStr, sizeof(timeStr), "%02d", i);  // 01, 02, ..., 99 のようにゼロ埋め
        lcd.setCursor(10, 1);
        lcd.print(timeStr);  // ゼロ埋めされた時間を表示
        delay(1000);
    }
}