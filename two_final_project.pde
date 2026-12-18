import processing.sound.*;
import processing.serial.*;
import java.util.HashMap;

Serial myPort;
SinOsc sine1;
SinOsc sine2;
HashMap<String, Float> noteFreqs = new HashMap<String, Float>();

String note1 = "";
String note2 = "";
float volumePerVoice = 0.25; // volume for audio

void setup() {
  size(500, 500);
  printArray(Serial.list());
  String portName = Serial.list()[5];
  println(portName);
  myPort = new Serial(this, portName, 19200);

  sine1 = new SinOsc(this);
  sine2 = new SinOsc(this);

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
}

void draw() {
  background(245);
  String rawData = myPort.readStringUntil('\n');
  if (rawData != null) {
    String trimmed = rawData.trim();
    if (trimmed.length() > 0) {
      handleSerialLine(trimmed);
    }
  }

  textSize(30);
  fill(80);
  text("ESP32 #1 Note: " + note1, 25, 360);
  text("ESP32 #2 Note: " + note2, 25, 390);
}

void handleSerialLine(String line) {
  int colonIndex = line.indexOf(':');
  if (colonIndex <= 0) return;

  String source = line.substring(0, colonIndex);
  String n = line.substring(colonIndex + 1).trim();

  if (source.equals("1")) {
    note1 = n;
    applyNoteToOsc(sine1, note1);
  } else if (source.equals("2")) {
    note2 = n;
    applyNoteToOsc(sine2, note2);
  }
}

// play corresponsing frequency for the note (n)through SinOsc osc
void applyNoteToOsc(SinOsc osc, String n) {
  Float freq = noteFreqs.get(n);
  if (freq != null) {
    osc.play(freq, volumePerVoice);
  } else {
    osc.stop();
  }
}
