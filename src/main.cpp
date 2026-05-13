#include <Arduino.h>
#include <Adafruit_NeoPixel.h>

// ── Pin & konfigurasi ─────────────────────────────────
#define RGB_LED_PIN   48      // WS2812 bawaan ESP32-S3-DevKitC-1
#define TOUCH_PIN     T4      // GPIO4 — sambungkan kabel/foil ke sini
#define TOUCH_THRESH  40000   // nilai turun di bawah ini = tersentuh

// ── LED ──────────────────────────────────────────────
Adafruit_NeoPixel led(1, RGB_LED_PIN, NEO_GRB + NEO_KHZ800);

// Daftar warna yang akan bergantian
const uint32_t COLORS[] = {
    led.Color(255,   0,   0),   // Merah
    led.Color(  0, 255,   0),   // Hijau
    led.Color(  0,   0, 255),   // Biru
    led.Color(255, 255,   0),   // Kuning
    led.Color(  0, 255, 255),   // Cyan
    led.Color(255,   0, 255),   // Magenta
    led.Color(255, 128,   0),   // Oranye
    led.Color(255, 255, 255),   // Putih
};
const uint8_t COLOR_COUNT = sizeof(COLORS) / sizeof(COLORS[0]);
uint8_t colorIndex = 0;

// ── Debounce sentuhan ─────────────────────────────────
bool     wasTouched   = false;
unsigned long lastTouchMs = 0;
#define  DEBOUNCE_MS  300

// ── Helper ───────────────────────────────────────────
void setColor(uint32_t color) {
    led.setPixelColor(0, color);
    led.show();
}

void setup() {
    Serial.begin(115200);
    led.begin();
    led.setBrightness(80);
    setColor(COLORS[colorIndex]);
    Serial.println("Touch sensor siap. Sentuh GPIO4 untuk ganti warna.");
}

void loop() {
    uint32_t val = touchRead(TOUCH_PIN);
    bool isTouched = (val < TOUCH_THRESH);

    // Rising edge (baru disentuh) + debounce
    if (isTouched && !wasTouched &&
        (millis() - lastTouchMs > DEBOUNCE_MS)) {

        lastTouchMs = millis();
        colorIndex = (colorIndex + 1) % COLOR_COUNT;
        setColor(COLORS[colorIndex]);
        Serial.printf("Touch! val=%lu  → warna ke-%d\n", val, colorIndex + 1);
    }

    wasTouched = isTouched;
    delay(10);
}