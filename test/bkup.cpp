#include <Arduino.h>

#define CON_BAUDRATE 9600
#define DATA_BAUDRATE 115200

const int M0_PIN = 4; // M0ピンのGPIO番号
const int M1_PIN = 5; // M1ピンのGPIO番号
const int AUX_PIN = 15;

uint8_t configCmd[] = {0xC0, 0x00, 0x06, 0x00, 0x00, 0x62, 0x00, 0x17, 0x03};
uint8_t checkCmd[] = {0xC1, 0x00, 0x06};

void setup()
{
    Serial.begin(115200);                    // デバッグ用のシリアル
    Serial2.begin(9600, SERIAL_8N1, 16, 17); // E220接続用のUART
    delay(1000);

    pinMode(AUX_PIN, INPUT);

    pinMode(M0_PIN, OUTPUT);
    pinMode(M1_PIN, OUTPUT);
    digitalWrite(M0_PIN, HIGH);
    digitalWrite(M1_PIN, HIGH);
    delay(100);

    while (Serial2.available())
        Serial2.read();

    Serial2.write(configCmd, sizeof(configCmd)); // バイナリ
}

void loop()
{
    Serial2.write(checkCmd, sizeof(checkCmd));
    if (Serial2.available())
    {
        Serial.print("Response: ");
        while (Serial2.available())
        {
            uint8_t b = Serial2.read();
            if (b < 16)
                Serial.print("0");
            Serial.print(b, HEX);
            Serial.print(" ");
        }
    }
    int attitude = digitalRead(AUX_PIN);
    Serial.print("AUX STATUS: ");
    Serial.print(attitude);

    Serial.println();
    delay(1000);
}
