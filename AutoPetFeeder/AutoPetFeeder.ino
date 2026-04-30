#include <HX711.h>
#include <Servo.h>
#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>

Servo myservo;
HX711 scale;

// Kredensial Blynk & WiFi [cite: 491, 492, 494]
#define BLYNK_TEMPLATE_ID "TMPL69GfjBKFe"
#define BLYNK_TEMPLATE_NAME "fixnih"
#define BLYNK_AUTH_TOKEN "tV2dziy5HJZDS29Jafk60x7bfncivKQ_"
#define BLYNK_PRINT Serial

char ssid[] = "dio";
char pass[] = "ytta1234";

// Konfigurasi Hardware Pins [cite: 507 - 513]
float CALIBRATION_FACTOR = 1608.0;
int LOADCELL_DOUT_PIN = D6;
int LOADCELL_SCK_PIN = D7;
int ledPinHijau = D1;
int ledPinMerah = D2;
int sudut_buka = 180;
int sudut_tutup = 1;

// Manajemen Penjadwalan & Power [cite: 526, 538]
unsigned long previousMillisLoadCell = 0;
const long intervalLoadCell = 1000; // Baca sensor tiap 1 detik
unsigned long lastBlynkCommand = 0;
const unsigned long SLEEP_TIMEOUT = 10000; // 10 detik idle sebelum sleep
bool isInSleepMode = false;
bool servoAttached = false;

void enterLightSleep() {
    if (!isInSleepMode) {
        Serial.println("Entering Light Sleep Mode...");
        isInSleepMode = true;
        if (servoAttached) {
            myservo.detach(); // Lepas servo untuk hemat daya [cite: 552]
            servoAttached = false;
        }
        digitalWrite(ledPinHijau, LOW);
        digitalWrite(ledPinMerah, LOW);
        WiFi.setSleepMode(WIFI_LIGHT_SLEEP); [cite: 554]
    }
}

void exitSleepMode() {
    if (isInSleepMode) {
        Serial.println("System Active...");
        isInSleepMode = false;
        WiFi.setSleepMode(WIFI_NONE_SLEEP); [cite: 558]
        lastBlynkCommand = millis();
    }
}

// Kontrol Servo via Aplikasi Blynk [cite: 590, 594]
BLYNK_WRITE(V1) {
    exitSleepMode();
    if (!servoAttached) {
        myservo.attach(D0); // GPIO 16 [cite: 593]
        servoAttached = true;
    }
    int statusTombol = param.asInt();
    if (statusTombol == 1) {
        myservo.write(sudut_buka); // Buka katup [cite: 595]
    } else {
        myservo.write(sudut_tutup); // Tutup katup [cite: 597]
    }
    lastBlynkCommand = millis();
}

void setup() {
    Serial.begin(115200);
    pinMode(ledPinHijau, OUTPUT);
    pinMode(ledPinMerah, OUTPUT);

    Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass); [cite: 617]
    
    scale.begin(LOADCELL_DOUT_PIN, LOADCELL_SCK_PIN);
    scale.set_scale(CALIBRATION_FACTOR); [cite: 622]
    scale.tare();

    WiFi.setSleepMode(WIFI_NONE_SLEEP);
    lastBlynkCommand = millis();
}

void loop() {
    Blynk.run();
    unsigned long currentMillis = millis();

    // Logika Sleep Mode [cite: 642]
    if (!isInSleepMode && (currentMillis - lastBlynkCommand >= SLEEP_TIMEOUT)) {
        enterLightSleep();
    }

    // Pembacaan Sensor Berat (Non-Blocking) [cite: 645]
    if (!isInSleepMode && (currentMillis - previousMillisLoadCell >= intervalLoadCell)) {
        previousMillisLoadCell = currentMillis;
        if (scale.is_ready()) {
            float beratGram = scale.get_units(5); // Rata-rata 5 pembacaan [cite: 648]
            
            // Update LED berdasarkan threshold [cite: 650 - 653]
            if (beratGram <= 13.0) {
                digitalWrite(ledPinHijau, LOW);
                digitalWrite(ledPinMerah, HIGH); // Indikasi pakan kosong
            } else {
                digitalWrite(ledPinHijau, HIGH); // Indikasi pakan tersedia
                digitalWrite(ledPinMerah, LOW);
            }
        }
    }
    if (isInSleepMode) { delay(100); } [cite: 657]
}
