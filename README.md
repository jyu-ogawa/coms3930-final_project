# coms3930-final_project
<img width="720" height="404" alt="Adobe Express - IMG_0012" src="https://github.com/user-attachments/assets/2729cce2-7d4d-4c3c-9704-8cc2523db27c" />

For the final project, we created an open-ended instrument controlled through hand movement, detected by ultrasonic distance sensors with ESP32s. Each board has its own Arduino sketch depending on its role (sender or host) and they communicate with each other through ESP-NOW. The audio implementation is done through the Processing script, which receives serial communication from the host ESP32 with sensor data from both boards and plays the note based on the hand/object placement in relation to the ultrasonic sensor.  

The Enclosure.stl corresponds to our custom enclosure for the project. It was inspired by arcade machines, referencing Taiko-no-Tatsujin from our Module 3 and our initial reference for this project. It was 3D printed using 0.2mm draft quality with tree support and 15% grid pattern infill.

The wiring is minimal and only requires connecting the ultrasonic sensor pins to the ESP32. For the Trig and Echo pins, they don't have to be exactly the same as shown below, but they have to be analog pins:
- VCC to 5V
- Gnd to G
- Trig to 26
- Echo to 27
<img width="713" height="423" alt="sized_schem_final_project" src="https://github.com/user-attachments/assets/a27e7d6f-ac94-43b4-b9fa-3718c2edf603" />

Make sure Processing is using the correct port corresponding to your host ESP32 and that all the necessary libraries are imported. 

The code for ESP-NOW was based on the Lab 3 code given in class and we referenced this [page](https://projecthub.arduino.cc/Aswinth/understanding-how-an-ultrasonic-sensor-works-behind-the-arduino-library-fe00f1) for the ultrasonic sensor usage. 

Design Documentations:
* [Akito](https://akitoyamauchi.com/courses/creative-embedded-systems/final-project/)
* [Julia](https://jyu-ogawa.github.io/coms3930/final_project.html)

# Code - Design Choices
To change the text colours for each note on the ESP32 displays:
```c++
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
```
To change which notes are played and the change, you have to modify the Arduino and the Processing sketches"
* Arduino (both scripts): change the NOTES[] array shown above
* Processing: change the elements in the HashMap noteFreqs:
```c
  noteFreqs.put("SOL3", 196.00);
  noteFreqs.put("LA3",  220.00);
  noteFreqs.put("SI3",  246.94);

  noteFreqs.put("DO4",  261.63);
  noteFreqs.put("RE4",  293.66);
  noteFreqs.put("MI4",  329.63);
  noteFreqs.put("FA4",  349.23);
  noteFreqs.put("SOL4", 392.00);
  noteFreqs.put("LA4",  440.00);
  noteFreqs.put("SI4",  493.88);

  noteFreqs.put("DO5",  523.25);
  noteFreqs.put("RE5",  587.33);
  ```
As observable in the code snippets above, the distance ranges for each note are hardcoded and they refer roughly to our convertion from the ultrasonic sensor reading to centimeter. The maximum distance is set to 61. 

  
To change the volume in Processing: ```float volumePerVoice = 0.25;```

# Code Explanation
For the sender board, the ESP-NOW communication is sent in loop(), since it has to send the data read from the ultrasonic sensor constantly:
```c
DistancePacket packet;
  packet.distance = distance;
  // send distance to other esp32 (1)
  esp_now_send(broadcastAddress, (uint8_t*)&packet, sizeof(packet));
```
Then its loop(), it matches its own note and sends to Processing and also sends the received distance from the sender board:
```c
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
```
For the host board, it is necessary to define the behaviour when it receives information from the sender:
```c
void onReceive(const esp_now_recv_info_t *info, const uint8_t *incomingData, int len) {
  if (len == sizeof(DistancePacket)) {
    DistancePacket packet;
    memcpy(&packet, incomingData, sizeof(DistancePacket));
    latestPeerDistance = packet.distance;
    newPeerDistance = true;
  }
}
```

