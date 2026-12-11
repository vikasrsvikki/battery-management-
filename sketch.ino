#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <DHTesp.h>

#define POT_PIN 34
#define DHT_PIN 15
#define GREEN_LED 25
#define YELLOW_LED 26
#define RED_LED 27
#define BUZZER_PIN 13

const char* WIFI_SSID = "Wokwi-GUEST";
const char* WIFI_PASSWORD = "";

// Replace this with your Firebase Realtime Database URL.
// Example: https://your-project-default-rtdb.firebaseio.com
const char* FIREBASE_URL = "https://megamp-smart-battery-mon-11ca4-default-rtdb.firebaseio.com" ;

const char* ROLL_NO = "4NI23EC121";

DHTesp dht;

unsigned long lastReadTime = 0;
unsigned long lastFirebaseTime = 0;

float batteryVoltage = 0.0;
float temperatureC = 0.0;
String batteryState = "GOOD";

void updateOutputs() {
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(YELLOW_LED, LOW);
  digitalWrite(RED_LED, LOW);
  digitalWrite(BUZZER_PIN, LOW);

  if (temperatureC > 45.0) {
    batteryState = "OVERHEAT";
    digitalWrite(RED_LED, HIGH);
    digitalWrite(BUZZER_PIN, HIGH);
  } else if (batteryVoltage < 11.8) {
    batteryState = "CRITICAL";
    digitalWrite(RED_LED, HIGH);
  } else if (batteryVoltage < 12.4) {
    batteryState = "LOW";
    digitalWrite(YELLOW_LED, HIGH);
  } else {
    batteryState = "GOOD";
    digitalWrite(GREEN_LED, HIGH);
  }
}

void readSensors() {
  int adcValue = analogRead(POT_PIN);
  batteryVoltage = (adcValue / 4095.0) * 15.0;

  TempAndHumidity data = dht.getTempAndHumidity();
  if (!isnan(data.temperature)) {
    temperatureC = data.temperature;
  }

  updateOutputs();

  Serial.printf("V=%.2f,T=%.1f,STATE=%s\n",
                batteryVoltage, temperatureC, batteryState.c_str());
}

void sendToFirebase() {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("Firebase skipped: WiFi not connected");
    return;
  }

  String basePath = String(FIREBASE_URL) + "/devices/" + ROLL_NO;
  String payload = "{\"v\":" + String(batteryVoltage, 2) +
                   ",\"t\":" + String(temperatureC, 1) +
                   ",\"state\":\"" + batteryState +
                   "\",\"ms\":" + String(millis()) + "}";

  WiFiClientSecure client;
  client.setInsecure();

  HTTPClient http;

  String latestUrl = basePath + "/latest.json";
  http.begin(client, latestUrl);
  http.addHeader("Content-Type", "application/json");
  int latestCode = http.PUT(payload);
  Serial.printf("Firebase latest HTTP: %d\n", latestCode);
  http.end();

  String historyUrl = basePath + "/history.json";
  http.begin(client, historyUrl);
  http.addHeader("Content-Type", "application/json");
  int historyCode = http.POST(payload);
  Serial.printf("Firebase history HTTP: %d\n", historyCode);
  http.end();
}

void setup() {
  Serial.begin(115200);

  pinMode(GREEN_LED, OUTPUT);
  pinMode(YELLOW_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  analogReadResolution(12);
  dht.setup(DHT_PIN, DHTesp::DHT22);

WiFi.mode(WIFI_STA);

Serial.println("Connecting to WiFi...");

WiFi.mode(WIFI_STA);

Serial.println("Connecting to WiFi...");

WiFi.begin(WIFI_SSID, WIFI_PASSWORD, 6);

unsigned long startAttempt = millis();

while (WiFi.status() != WL_CONNECTED &&
       millis() - startAttempt < 60000) {
  delay(500);
  Serial.print(".");
}

Serial.println();

if (WiFi.status() == WL_CONNECTED) {
  Serial.println("WIFI CONNECTED!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
} else {
  Serial.println("WIFI CONNECTION FAILED!");
}

Serial.println("Smart Battery Monitor starting");
}

void loop() {
  unsigned long now = millis();

  if (now - lastReadTime >= 2000 || lastReadTime == 0) {
    lastReadTime = now;
    readSensors();
  }

  if (WiFi.status() != WL_CONNECTED) {
    static unsigned long lastReconnectAttempt = 0;
    if (now - lastReconnectAttempt >= 5000) {
      lastReconnectAttempt = now;
      WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    }
  }

  if (now - lastFirebaseTime >= 10000) {
    lastFirebaseTime = now;
    sendToFirebase();
  }

  delay(10);
}

