#include <Arduino.h>

// Change these pins if your wiring is different.
static const uint8_t SENSOR_PRESENCE_PIN = D5; // LD2420 OUT -> D5
static const uint8_t LED_PIN = LED_BUILTIN;    // ESP8266 onboard LED

// Most modules drive OUT HIGH when presence is detected.
static const uint8_t SENSOR_ACTIVE_STATE = HIGH;

static const unsigned long FAST_BLINK_MS = 120;
static const unsigned long SLOW_BLINK_MS = 900;

bool ledLogicalOn = false;
bool lastPresence = false;
unsigned long lastToggleMs = 0;

void writeLed(bool logicalOn) {
    // ESP8266 built-in LED is active LOW.
    digitalWrite(LED_PIN, logicalOn ? LOW : HIGH);
}

void setup() {
    pinMode(SENSOR_PRESENCE_PIN, INPUT);
    pinMode(LED_PIN, OUTPUT);
    writeLed(false);

    Serial.begin(115200);
    delay(100);
    Serial.println();
    Serial.println("LD2420 presence monitor started");
}

void loop() {
    const bool presence =
        (digitalRead(SENSOR_PRESENCE_PIN) == SENSOR_ACTIVE_STATE);

    if (presence != lastPresence) {
        Serial.print("Presence: ");
        Serial.println(presence ? "DETECTED" : "CLEAR");
        lastPresence = presence;
    }

    const unsigned long now = millis();
    const unsigned long blinkInterval =
        presence ? FAST_BLINK_MS : SLOW_BLINK_MS;

    if (now - lastToggleMs >= blinkInterval) {
        ledLogicalOn = !ledLogicalOn;
        writeLed(ledLogicalOn);
        lastToggleMs = now;
    }
}
