#include <WiFi.h>
#include <esp_now.h>
#include <Wire.h>
#include <BH1750.h>

BH1750 lightMeter;

uint8_t peerMAC[] = {0x14,0x33,0x5C,0x30,0x19,0xF8}; // MAC ESP32 nhận

typedef struct __attribute__((packed)){
  float lux;
} Data;

Data data;

// Callback khi gửi
void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
  Serial.print("Trang thai gui: ");
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Thanh cong" : "That bai");
}

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);

  Wire.begin(21,22); // SDA, SCL
  lightMeter.begin();

  if(esp_now_init() != ESP_OK){
    Serial.println("Loi ESP-NOW");
    return;
  }

  esp_now_register_send_cb(OnDataSent);

  esp_now_peer_info_t peerInfo = {};
  memcpy(peerInfo.peer_addr, peerMAC, 6);
  peerInfo.channel = 0;
  peerInfo.encrypt = false;
  esp_now_add_peer(&peerInfo);
}

void loop() {
  data.lux = lightMeter.readLightLevel();

  esp_err_t result = esp_now_send(peerMAC, (uint8_t *)&data, sizeof(data));
  if(result == ESP_OK){
    Serial.print("Gui Lux: "); Serial.println(data.lux);
  }else{
    Serial.println("Gui that bai");
  }
  delay(2000);
}