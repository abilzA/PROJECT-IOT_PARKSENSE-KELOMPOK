#include <Arduino.h>
#include <ArduinoJson.h>

// 1 = millis-based scheduling, 0 = deliberate delay() for comparison.
#define MODE_NON_BLOCKING 1

struct ParkingSlot {
  const char *name;
  uint8_t trigPin;
  uint8_t echoPin;
  uint8_t greenPin;
  uint8_t redPin;
  float distanceCm;
  bool valid;
  bool occupied;
};

constexpr float OCCUPIED_THRESHOLD_CM = 10.0f;
constexpr unsigned long ECHO_TIMEOUT_US = 30000UL;
constexpr unsigned long NORMAL_TELEMETRY_MS = 2000UL;
constexpr unsigned long FAST_TELEMETRY_MS = 500UL;
constexpr unsigned long BUTTON_DEBOUNCE_MS = 50UL;
constexpr uint8_t BUTTON_PIN = 15;

ParkingSlot slots[] = {
    {"A", 18, 34, 23, 22, 0.0f, false, false},
    {"B", 19, 35, 25, 26, 0.0f, false, false},
};

bool fastTelemetryMode = false;
bool buttonLastReading = HIGH;
bool buttonStableState = HIGH;
unsigned long buttonChangedAtMs = 0;
unsigned long lastTelemetryAtMs = 0;
unsigned long telemetrySequence = 0;

unsigned long telemetryIntervalMs() {
  return fastTelemetryMode ? FAST_TELEMETRY_MS : NORMAL_TELEMETRY_MS;
}

void emitBootEvent() {
  JsonDocument doc;
  doc["event"] = "boot";
  doc["device_id"] = "parksense-esp32-01";
  doc["message"] = "ParkSense siap";
  serializeJson(doc, Serial);
  Serial.println();
}

void emitButtonEvent() {
  JsonDocument doc;
  doc["event"] = "button_pressed";
  doc["uptime_ms"] = millis();
  doc["fast_telemetry"] = fastTelemetryMode;
  doc["telemetry_interval_ms"] = telemetryIntervalMs();
  serializeJson(doc, Serial);
  Serial.println();
}

void emitTelemetry() {
  JsonDocument doc;
  doc["event"] = "telemetry";
  doc["device_id"] = "parksense-esp32-01";
  doc["seq"] = ++telemetrySequence;
  doc["uptime_ms"] = millis();
  doc["mode"] = MODE_NON_BLOCKING ? "non-blocking" : "blocking";
  doc["fast_telemetry"] = fastTelemetryMode;
  doc["telemetry_interval_ms"] = telemetryIntervalMs();

  JsonArray slotArray = doc["slots"].to<JsonArray>();
  for (const ParkingSlot &slot : slots) {
    JsonObject item = slotArray.add<JsonObject>();
    item["name"] = slot.name;
    item["valid"] = slot.valid;
    if (slot.valid) {
      item["distance_cm"] = slot.distanceCm;
      item["occupied"] = slot.occupied;
      item["status"] = slot.occupied ? "TERISI" : "KOSONG";
    } else {
      item["distance_cm"] = nullptr;
      item["occupied"] = nullptr;
      item["status"] = "TIDAK_TERBACA";
    }
  }

  serializeJson(doc, Serial);
  Serial.println();
}

float readDistanceCm(const ParkingSlot &slot) {
  digitalWrite(slot.trigPin, LOW);
  delayMicroseconds(3);
  digitalWrite(slot.trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(slot.trigPin, LOW);

  const unsigned long duration = pulseIn(slot.echoPin, HIGH, ECHO_TIMEOUT_US);
  if (duration == 0) {
    return -1.0f;
  }
  return duration * 0.0343f / 2.0f;
}

void updateSlot(ParkingSlot &slot) {
  const float distance = readDistanceCm(slot);
  slot.valid = distance >= 0.0f;
  if (!slot.valid) {
    digitalWrite(slot.greenPin, LOW);
    digitalWrite(slot.redPin, LOW);
    return;
  }

  slot.distanceCm = distance;
  slot.occupied = distance <= OCCUPIED_THRESHOLD_CM;
  digitalWrite(slot.greenPin, slot.occupied ? LOW : HIGH);
  digitalWrite(slot.redPin, slot.occupied ? HIGH : LOW);
}

void handleButton() {
  const bool reading = digitalRead(BUTTON_PIN);
  const unsigned long now = millis();
  if (reading != buttonLastReading) {
    buttonLastReading = reading;
    buttonChangedAtMs = now;
  }

  if ((now - buttonChangedAtMs) >= BUTTON_DEBOUNCE_MS &&
      reading != buttonStableState) {
    buttonStableState = reading;
    if (buttonStableState == LOW) {
      fastTelemetryMode = !fastTelemetryMode;
      emitButtonEvent();
    }
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  for (ParkingSlot &slot : slots) {
    pinMode(slot.trigPin, OUTPUT);
    pinMode(slot.echoPin, INPUT);
    pinMode(slot.greenPin, OUTPUT);
    pinMode(slot.redPin, OUTPUT);
    digitalWrite(slot.trigPin, LOW);
    digitalWrite(slot.greenPin, LOW);
    digitalWrite(slot.redPin, LOW);
  }
  lastTelemetryAtMs = millis();
  emitBootEvent();
}

void loop() {
#if MODE_NON_BLOCKING == 0
  // Deliberate wait so button response can be compared with the millis mode.
  delay(telemetryIntervalMs());
#endif

  handleButton();
  for (ParkingSlot &slot : slots) {
    updateSlot(slot);
  }

#if MODE_NON_BLOCKING == 1
  const unsigned long now = millis();
  if (now - lastTelemetryAtMs >= telemetryIntervalMs()) {
    lastTelemetryAtMs = now;
    emitTelemetry();
  }
#else
  lastTelemetryAtMs = millis();
  emitTelemetry();
#endif
}
