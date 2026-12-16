#include <WiFi.h>
#include <esp_now.h>

#define PRESSURE_PIN 34
#define ALCOHOL_PIN 35
#define LED_PIN 18
#define BUZZER_PIN 19

// Bike ESP32 MAC address
uint8_t bikeAddress[] = {
  0x30, 0x76, 0xF5, 0x94, 0xC9, 0x00
};

// Pressure thresholds
int pressureON = 2500;
int pressureOFF = 2000;

// Temporary MQ-2 test threshold
int alcoholThreshold = 800;

// Motor state
bool motorState = false;

// Delayed shutdown
bool shutdownPending = false;
unsigned long shutdownStartTime = 0;

const unsigned long shutdownDelay = 10000;

void sendMotorCommand(char command) {

  esp_err_t result = esp_now_send(
    bikeAddress,
    (uint8_t *)&command,
    sizeof(command)
  );

  if (result == ESP_OK) {
    Serial.print("Wireless command sent: ");
    Serial.println(command);
  } else {
    Serial.println("Wireless sending failed");
  }
}

void setup() {

  Serial.begin(115200);
  delay(1000);

  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(LED_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);

  WiFi.mode(WIFI_STA);

  Serial.println("SMART HELMET STARTING");

  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW initialization failed");
    return;
  }

  esp_now_peer_info_t peerInfo = {};

  memcpy(peerInfo.peer_addr, bikeAddress, 6);
  peerInfo.channel = 0;
  peerInfo.encrypt = false;

  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println("Peer connection failed");
    return;
  }

  Serial.println("SMART HELMET READY");
}

void loop() {

  // Read pressure sensor
  long pressureTotal = 0;

  for (int i = 0; i < 10; i++) {
    pressureTotal += analogRead(PRESSURE_PIN);
    delay(10);
  }

  int pressureValue = pressureTotal / 10;

  // Read MQ-2 sensor
  long alcoholTotal = 0;

  for (int i = 0; i < 10; i++) {
    alcoholTotal += analogRead(ALCOHOL_PIN);
    delay(10);
  }

  int alcoholValue = alcoholTotal / 10;

  // Pressure detection with hysteresis
  bool helmetWorn;

  if (!motorState) {
    helmetWorn = pressureValue >= pressureON;
  } else {
    helmetWorn = pressureValue >= pressureOFF;
  }

  // Gas detection
  bool gasDetected = alcoholValue >= alcoholThreshold;

  // Safe condition
  bool safeCondition = helmetWorn && !gasDetected;

  // Start or cancel shutdown countdown
  if (!safeCondition && motorState && !shutdownPending) {

    shutdownPending = true;
    shutdownStartTime = millis();

    Serial.println("WARNING! MOTOR WILL STOP IN 10 SECONDS");
  }

  if (safeCondition && shutdownPending) {

    shutdownPending = false;

    Serial.println("Condition safe - Shutdown cancelled");
  }

  // Turn motor ON when safe
  if (safeCondition && !motorState) {

    motorState = true;
    sendMotorCommand('1');

    Serial.println("MOTOR ON");
  }

  // Stop motor after 10 seconds
  if (shutdownPending) {

    unsigned long elapsed =
      millis() - shutdownStartTime;

    unsigned long remaining =
      (shutdownDelay - elapsed) / 1000;

    Serial.print("WARNING - Motor OFF in ");
    Serial.print(remaining);
    Serial.println(" seconds");

    if (elapsed >= shutdownDelay) {

      motorState = false;
      shutdownPending = false;

      sendMotorCommand('0');

      Serial.println("10 SECONDS COMPLETED - MOTOR OFF");
    }
  }

  // Buzzer sounds during warning
  digitalWrite(
    BUZZER_PIN,
    shutdownPending ? HIGH : LOW
  );

  // LED indicates motor state
  digitalWrite(
    LED_PIN,
    motorState ? HIGH : LOW
  );

  Serial.print("Pressure: ");
  Serial.print(pressureValue);

  Serial.print(" | MQ2: ");
  Serial.print(alcoholValue);

  Serial.print(" | Motor: ");
  Serial.print(motorState ? "ON" : "OFF");

  Serial.print(" | Warning: ");
  Serial.println(shutdownPending ? "YES" : "NO");

  delay(200);
}