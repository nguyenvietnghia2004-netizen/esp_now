#include <WiFi.h>
#include <esp_now.h>

typedef struct __attribute__((packed)){
  float lux;
} Data;

// Callback khi nhận
void OnDataRecv(const uint8_t *mac, const uint8_t *incomingData, int len){
  Data recvData;
  memcpy(&recvData, incomingData, sizeof(recvData));
  Serial.print("Nhan Lux: ");
  Serial.println(recvData.lux);
}

void setup(){
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);

  if(esp_now_init() != ESP_OK){
    Serial.println("Loi ESP-NOW");
    return;
  }

  esp_now_register_recv_cb(OnDataRecv);
}

void loop(){
  // Không cần làm gì, chỉ nhận dữ liệu
  delay(1000);
}