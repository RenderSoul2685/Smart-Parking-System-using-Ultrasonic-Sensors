#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// OLED
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// WiFi
const char* WIFI_SSID = "YOUR_SSID";
const char* WIFI_PASS = "YOUR_PASSWORD";
WebServer server(80);


// Buzzer
const int BUZZER_PIN = 19;

// Slot sensors TRIG and ECHO pairs
struct UPair { int trig; int echo; };
UPair pairs[4] = {
  {5, 17},
  {16, 4},
  {27, 26},
  {25, 33}
};

// LED pairs per slot green and red
struct LPair { int green; int red; };
LPair leds[4] = {
  {12, 2},
  {14, 13},
  {32, 23},
  {15, 0} // note GPIO 34 is input only on many boards, replaced with 0
};

// Slot state
struct Slot {
  bool occupied;
  bool pending;
  unsigned long lastChange;
  float lastAvg;
};
Slot slots[4];

const float THRESHOLD_CM[4] = {35.0, 35.0, 35.0, 35.0};
const int READS = 5;
const unsigned long DEBOUNCE_MS = 800;

long readPulseCM(int trig, int echo) {
  digitalWrite(trig, LOW); delayMicroseconds(3);
  digitalWrite(trig, HIGH); delayMicroseconds(10);
  digitalWrite(trig, LOW);
  long us = pulseIn(echo, HIGH, 30000);
  if (us == 0) return 9999;
  float cm = us / 58.0;
  return (long)cm;
}

float averageDistance(int idx) {
  float vals[READS];
  for (int i = 0; i < READS; i++) {
    vals[i] = readPulseCM(pairs[idx].trig, pairs[idx].echo);
    delay(30);
  }
  // simple outlier trim
  float sum = 0;
  float maxv = vals[0], minv = vals[0];
  for (int i = 0; i < READS; i++) {
    if (vals[i] > maxv) maxv = vals[i];
    if (vals[i] < minv) minv = vals[i];
    sum += vals[i];
  }
  sum -= maxv; sum -= minv;
  return sum / (READS - 2);
}

void updateIndicators(int idx, bool occupied) {
  digitalWrite(leds[idx].green, occupied ? LOW : HIGH);
  digitalWrite(leds[idx].red,   occupied ? HIGH : LOW);
}

void beepFullAlert() {
  digitalWrite(BUZZER_PIN, HIGH); delay(150);
  digitalWrite(BUZZER_PIN, LOW);  delay(200);
  digitalWrite(BUZZER_PIN, HIGH); delay(150);
  digitalWrite(BUZZER_PIN, LOW);
}


void drawOLED(int freeCnt) {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.print("Parking Slots Free ");
  display.print(freeCnt);
  display.print(" of 4");

  display.setCursor(0, 16);
  display.print("S1 ");
  display.print(slots[0].occupied ? "O" : "F");
  display.print("   S2 ");
  display.print(slots[1].occupied ? "O" : "F");
  display.setCursor(0, 28);
  display.print("S3 ");
  display.print(slots[2].occupied ? "O" : "F");
  display.print("   S4 ");
  display.print(slots[3].occupied ? "O" : "F");
  display.display();
}

String htmlPage(int freeCnt) {
  String h = "<!doctype html><html><head><meta http-equiv='refresh' content='3'/><meta name='viewport' content='width=device-width,initial-scale=1'><title>Smart Parking</title></head><body>";
  h += "<h2>Parking Slots Free " + String(freeCnt) + " of 4</h2><ul>";
  for (int i = 0; i < 4; i++) {
    h += "<li>Slot " + String(i + 1) + ": " + String(slots[i].occupied ? "Occupied" : "Free") + "</li>";
  }
  h += "</ul></body></html>";
  return h;
}

void handleRoot() {
  int occ = 0;
  for (int i = 0; i < 4; i++) if (slots[i].occupied) occ++;
  int freeCnt = 4 - occ;
  server.send(200, "text/html", htmlPage(freeCnt));
}

void setup() {
  Serial.begin(115200);

  // Pins
  pinMode(BUZZER_PIN, OUTPUT);
  for (int i = 0; i < 4; i++) {
    pinMode(pairs[i].trig, OUTPUT);
    pinMode(pairs[i].echo, INPUT);
    pinMode(leds[i].green, OUTPUT);
    pinMode(leds[i].red, OUTPUT);
    slots[i] = {false, false, 0, 9999};
    updateIndicators(i, false);
  }


  // OLED
  Wire.begin(21, 22);
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.clearDisplay();
  display.display();

  // WiFi
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  unsigned long startWi = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - startWi < 10000) {
    delay(250);
  }
  server.on("/", handleRoot);
  server.begin();

  drawOLED(4);
}

void loop() {
  server.handleClient();

  // Read and decide per slot
  unsigned long now = millis();
  for (int i = 0; i < 4; i++) {
    float avg = averageDistance(i);
    bool occDecision = avg < THRESHOLD_CM[i];
    // debounce
    if (occDecision != slots[i].occupied) {
      if (!slots[i].pending) {
        slots[i].pending = true;
        slots[i].lastChange = now;
      } else if (now - slots[i].lastChange > DEBOUNCE_MS) {
        slots[i].occupied = occDecision;
        slots[i].pending = false;
        updateIndicators(i, slots[i].occupied);
      }
    } else {
      slots[i].pending = false;
    }
    slots[i].lastAvg = avg;
  }

  // Compute free count
  int occ = 0;
  for (int i = 0; i < 4; i++) if (slots[i].occupied) occ++;
  int freeCnt = 4 - occ;

  // UI updates
  static unsigned long lastUi = 0;
  if (millis() - lastUi > 800) {
    drawOLED(freeCnt);
    lastUi = millis();
  }

  // Alert logic (beeps if no free parking spots left)
  static unsigned long lastAlert = 0;
  if (millis() - lastAlert > 5000) {
    if (freeCnt == 0) {
      beepFullAlert();
    }
    lastAlert = millis();
  }
}
