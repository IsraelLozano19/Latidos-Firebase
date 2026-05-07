#include <WiFi.h>
#include <HTTPClient.h>

// ===== WIFI =====
#define WIFI_SSID ""
#define WIFI_PASSWORD ""

// ===== FIREBASE =====
String FIREBASE_URL = "";

// ===== PINES =====
#define ECG_PIN 34
#define LO_PLUS 25
#define LO_MINUS 26

void setup() {

  Serial.begin(115200);

  pinMode(LO_PLUS, INPUT);
  pinMode(LO_MINUS, INPUT);

  analogReadResolution(12);

  // ===== WIFI =====
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  Serial.print("Conectando WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi conectado");
}

void loop() {

  // Verificar electrodos
  if ((digitalRead(LO_PLUS) == 1) || (digitalRead(LO_MINUS) == 1)) {

    Serial.println("Electrodos desconectados");

  } else {

    int signal = analogRead(ECG_PIN);

    // Mostrar señal en Serial Plotter
    Serial.println(signal);

    // ===== ENVIAR A FIREBASE =====
    if (WiFi.status() == WL_CONNECTED) {

      HTTPClient http;

      http.begin(FIREBASE_URL);

      http.addHeader("Content-Type", "application/json");

      int httpResponseCode = http.PUT(String(signal));

      Serial.print("HTTP Response: ");
      Serial.println(httpResponseCode);

      http.end();
    }
  }

  delay(50);
}