// ESP32 Host (1) NOTE PLAYER WITH ESP32 - Communicate with Processing

#include <WiFi.h>
#include <esp_now.h>
#include <TFT_eSPI.h>

#define TRIG_PIN 26
#define ECHO_PIN 27

TFT_eSPI tft = TFT_eSPI();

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

// packet sent for esp32-now communication (distance)
struct DistancePacket {
  long distance;
};

// Peer connection with ESP-NOW (from Prof.)
uint8_t broadcastAddress[] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};

volatile bool newPeerDistance = false;
long latestPeerDistance = -1;

void onReceive(const esp_now_recv_info_t *info, const uint8_t *incomingData, int len) {
  if (len == sizeof(DistancePacket)) {
    DistancePacket packet;
    memcpy(&packet, incomingData, sizeof(DistancePacket));
    latestPeerDistance = packet.distance;
    newPeerDistance = true;
  }
}

void setupEspNow() {
  WiFi.mode(WIFI_STA);
  if (esp_now_init() != ESP_OK) {
    tft.fillScreen(TFT_BLACK);
    tft.setTextColor(TFT_RED);
    tft.drawString("ESP-NOW Error", 10, 60, 2);
    while (true) delay(1000);
  }
  esp_now_register_recv_cb(onReceive);

  esp_now_peer_info_t peer = {};
  memcpy(peer.peer_addr, broadcastAddress, 6);
  peer.channel = 0;
  peer.encrypt = false;
  esp_now_add_peer(&peer);
}

// Return the matching note for the distance range, determined by the array NOTES[]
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

// Display the note sensed by this board on its display
void displayLocalNote(long distance) {
  tft.setCursor(tft.width() / 2 -15, tft.height() / 2);
  const Note* matched = findNote(distance);

  if (matched != nullptr) {
    tft.setTextColor((*matched).colour);
    tft.println((*matched).tftLabel);
    Serial.print("1:"); // so processing now it comes from board 1
    Serial.println((*matched).serialLabel);
  } else { // distance out of range
    tft.setTextColor(TFT_WHITE);
    tft.println("-");
    Serial.println("1: ");
  }
}

void setup() {
  pinMode(TRIG_PIN,OUTPUT);
  pinMode(ECHO_PIN,INPUT);
  Serial.begin(19200);
  setupEspNow();

  tft.init();
  tft.setRotation(1); // 1 = landscape, 2 = portrait
  tft.fillScreen(TFT_BLACK);
  tft.setTextSize(3);
}


void loop() {
  // code based for ultrasonic sensor: on https://projecthub.arduino.cc/Aswinth/understanding-how-an-ultrasonic-sensor-works-behind-the-arduino-library-fe00f1
  digitalWrite(TRIG_PIN,LOW);
  delay(2);
  digitalWrite(TRIG_PIN,HIGH);
  delay(10);
  digitalWrite(TRIG_PIN,LOW);
  long duration = pulseIn(ECHO_PIN,HIGH);
  long distance=duration*0.034/2; //speed of sound=340 m/s =0.034 cm/microsecond

  tft.fillScreen(TFT_BLACK);
  displayLocalNote(distance);

  // check for peer connection sending their distance/note measuring
  if (newPeerDistance) {
    noInterrupts();
    long peerDist = latestPeerDistance;
    newPeerDistance = false;
    interrupts();

    const Note* peerMatched = findNote(peerDist);
    const char* peerLabel = (peerMatched != nullptr) ? (*peerMatched).serialLabel : "nothing";
    Serial.print("2:");
    Serial.println(peerLabel);
  }

  delay(200);
}
