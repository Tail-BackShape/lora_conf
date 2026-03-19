#include <Arduino.h>
#include "esp32_e220900t22s_jp_lib_v2.h"

#define CON_BAUDRATE 115200
uint8_t checkCmd[] = {0xC1, 0x00, 0x06};

CLoRa lora;
LoRaConfigItem_t config;

void setup()
{
    SerialMon.begin(CON_BAUDRATE);
    delay(1000);

    pinMode(LoRa_AUXPin, INPUT);

    lora.SetDefaultConfigValue(config);

    /*GNSS*/
    config.own_address = 0x0000;
    config.baud_rate = 0b111;      // 9600 bps
    config.air_data_rate = 0b00010;
    config.subpacket_size = 0b00;
    config.rssi_ambient_noise_flag = 0b0;
    config.transmitting_power = 0b00;
    config.own_channel = 0x01;
    config.rssi_byte_flag = 0b0;
    config.transmission_method_type = 0b0;
    config.wor_cycle = 0b111;
    config.encryption_key = 0x0000;

    /*MAVLINK*/
    // config.own_address = 0x0000;
    // config.baud_rate = 0b111; // 9600 bps
    // config.air_data_rate = 0b00010;
    // config.subpacket_size = 0b00;
    // config.rssi_ambient_noise_flag = 0b0;
    // config.transmitting_power = 0b00;
    // config.own_channel = 0x02;
    // config.rssi_byte_flag = 0b0;
    // config.transmission_method_type = 0b0;
    // config.wor_cycle = 0b111;
    // config.encryption_key = 0x0000;

    int ret = lora.InitLoRaModule(config);
    if (ret == 0)
    {
        SerialMon.println("LoRa config write succeeded.");
    }
    else
    {
        SerialMon.println("LoRa config write failed.");
    }
}

void loop()
{
    SerialLoRa.write(checkCmd, sizeof(checkCmd));
    delay(100);

    if (SerialLoRa.available())
    {
        SerialMon.print("Response: ");
        while (SerialLoRa.available())
        {
            uint8_t b = SerialLoRa.read();
            if (b < 16)
                SerialMon.print("0");
            SerialMon.print(b, HEX);
            SerialMon.print(" ");
        }
    }
    int attitude = digitalRead(LoRa_AUXPin);
    SerialMon.print("AUX STATUS: ");
    SerialMon.print(attitude);

    SerialMon.println();
    delay(1000);
}
