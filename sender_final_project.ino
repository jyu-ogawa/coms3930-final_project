// ESP32 Sender (2)- NOTE PLAYER WITH ESP32 - Communicate with Processing
#include <TFT_eSPI.h>
#include <WiFi.h>
#include <esp_now.h>

#define TRIG_PIN 26
#define ECHO_PIN 27

TFT_eSPI tft = TFT_eSPI();

uint8_t broadcastAddress[] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};

struct DistancePacket {
  long distance;
};

struct Note {
  int maxDistance;      
  const char* tftLabel;
  const char* serialLabel;
  uint16_t colour;
};

const Note NOTES[] = {
  {  6, "SOL", "SOL3", TFT_DARKGREEN },
  { 11, "LA",  "LA3",  TFT_DARKCYAN },
  { 16, "SI",  "SI3",  TFT_MAROON },
  { 21, "DO",  "DO4",  TFT_PURPLE },
  { 26, "RE",  "RE4",  TFT_BLUE },
  { 31, "MI",  "MI4",  TFT_GREEN },
  { 36, "FA",  "FA4",  TFT_CYAN },
  { 41, "SOL", "SOL4", TFT_PINK },
  { 46, "LA",  "LA4",  TFT_MAGENTA },
  { 51, "SI",  "SI4",  TFT_YELLOW },
  { 56, "DO",  "DO5",  TFT_ORANGE },
  { 61, "RE",  "RE5",  TFT_RED }
};

const size_t NUM_NOTES = sizeof(NOTES) / sizeof(NOTES[0]);

// code for ESP-NOW from Prof. 
void setupEspNow() {
  WiFi.mode(WIFI_STA);
  if (esp_now_init() != ESP_OK) {
    while (true) {
      delay(1000);
    }
  }

  // no onReceive, not expected to happen

  esp_now_peer_info_t peer = {};
  memcpy(peer.peer_addr, broadcastAddress, 6);
  peer.channel = 0;
  peer.encrypt = false;
  esp_now_add_peer(&peer);
}


const Note* findNote(long distance) {
  if (distance >= 0) {
    for (size_t i = 0; i < NUM_NOTES; i++) {
      if (distance < NOTES[i].maxDistance) {
        return &NOTES[i]; 
      }
    }
  }
  return nullptr;
}

void displayLocalNote(long distance) {
  tft.setCursor(tft.width() / 2 - 15, tft.height() / 2);
  const Note* matched = findNote(distance);

  if (matched != nullptr) {
    tft.setTextColor((*matched).colour);
    tft.println((*matched).tftLabel);
    Serial.print("1:");
    Serial.println((*matched).serialLabel);
  } else {
    tft.setTextColor(TFT_WHITE);
    tft.println("-");
    Serial.println("1: ");
  }
}

void setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  Serial.begin(19200);
  tft.init();
  tft.setRotation(1); // 1 = landscape, 2 = portrait
  tft.fillScreen(TFT_BLACK);
  setupEspNow();
  tft.setTextSize(3);
}

void loop() {
  // code for ultrasonic sensor based on https://projecthub.arduino.cc/Aswinth/understanding-how-an-ultrasonic-sensor-works-behind-the-arduino-library-fe00f1
  digitalWrite(TRIG_PIN,LOW);
  delay(2);
  digitalWrite(TRIG_PIN,HIGH);
  delay(10);
  digitalWrite(TRIG_PIN,LOW);
  long duration = pulseIn(ECHO_PIN,HIGH);
  long distance=duration*0.034/2; 

  DistancePacket packet;
  packet.distance = distance;
  // send distance to other esp32 (1)
  esp_now_send(broadcastAddress, (uint8_t*)&packet, sizeof(packet));
  tft.fillScreen(TFT_BLACK);
  displayLocalNote(distance);

  delay(200);
}