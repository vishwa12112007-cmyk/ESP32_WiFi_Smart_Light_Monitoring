#include <WiFi.h>
#include <HTTPClient.h>

// WiFi Details
const char* ssid = "Wokwi-GUEST";
const char* password = "";

// ThingSpeak Details
const char* server = "http://api.thingspeak.com/update";

// Replace with your NEW ThingSpeak Write API Key
String apiKey = "48L2EH4013CYTVR7";

// Sensor and LED Pins
#define LDR_PIN 34
#define LED_PIN 2

// Buffer Settings
const int BUFFER_SIZE = 20;
int readings[BUFFER_SIZE];

int head = 0;
int tail = 0;
int count = 0;

// Timer Variables
unsigned long lastRead = 0;
unsigned long lastUpload = 0;
unsigned long startTime = 0;

bool disconnected = false;
bool reconnected = false;

void setup() {

  Serial.begin(115200);

  pinMode(LDR_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);

  Serial.println("ESP32 Starting...");

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  Serial.println("Connecting to WiFi...");

  startTime = millis();
}

// Save readings in buffer
void saveReading(int value) {

  if (count < BUFFER_SIZE) {

    readings[head] = value;

    head = (head + 1) % BUFFER_SIZE;

    count++;

    Serial.println("Reading saved in buffer");

  } else {

    Serial.println("Buffer Full!");
  }
}

// Upload readings to ThingSpeak
void uploadReading() {

  if (WiFi.status() == WL_CONNECTED && count > 0) {

    HTTPClient http;

    int value = readings[tail];

    String url = String(server) +
                 "?api_key=" + apiKey +
                 "&field1=" + String(value);

    http.begin(url);

    int response = http.GET();

    if (response > 0 && response < 400) {

      Serial.println("Data uploaded successfully!");

      tail = (tail + 1) % BUFFER_SIZE;

      count--;

    } else {

      Serial.println("Upload failed! Data kept in buffer.");
    }

    http.end();
  }
}

void loop() {

  unsigned long currentTime = millis();

  // Test WiFi disconnection after 45 seconds
  if (currentTime - startTime >= 45000 && !disconnected) {

    WiFi.disconnect(false, false);

    disconnected = true;

    Serial.println("WiFi Disconnected!");
  }

  // Reconnect after 75 seconds
  if (currentTime - startTime >= 75000 && !reconnected) {

    Serial.println("Reconnecting to WiFi...");

    WiFi.begin(ssid, password);

    reconnected = true;
  }

  // Check WiFi status
  if (WiFi.status() == WL_CONNECTED) {

    digitalWrite(LED_PIN, HIGH);

  } else {

    digitalWrite(LED_PIN, LOW);
  }

  // Read LDR every 5 seconds
  if (currentTime - lastRead >= 5000) {

    lastRead = currentTime;

    int lightValue = analogRead(LDR_PIN);

    Serial.print("LDR Reading: ");
    Serial.println(lightValue);

    saveReading(lightValue);
  }

  // Upload every 16 seconds
  if (currentTime - lastUpload >= 16000) {

    lastUpload = currentTime;

    if (WiFi.status() == WL_CONNECTED) {

      uploadReading();

    } else {

      Serial.println("WiFi Offline! Reading stored.");
    }
  }
}
