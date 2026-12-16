#include <WiFi.h>
#include <esp_now.h>

#define UNO_TX 17
#define UNO_RX 16

void onReceive(const esp_now_recv_info_t *info,
               const uint8_t *data, int len) {

  if (len != 1) return;

  char command = (char)data[0];

  if (command == '1' || command == '0') {
    Serial2.write(command);

    Serial.print("Received from helmet: ");
    Serial.println(command);
  }
}

void setup() {
  Serial.begin(115200);

  // UART connection to Arduino Uno
  Serial2.begin(9600, SERIAL_8N1, UNO_RX, UNO_TX);

  WiFi.mode(WIFI_STA);

  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW initialization failed");
    return;
  }

  esp_now_register_recv_cb(onReceive);

  Serial.println("BIKE RECEIVER READY");
}

void loop() {
}