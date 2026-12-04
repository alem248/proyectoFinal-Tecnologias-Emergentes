#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>

namespace {
constexpr int PIN_LUMINOSIDAD = 34;
constexpr unsigned long INTERVALO_LECTURA_MS = 1000;

WebServer servidor(80);
int lecturaAnalogica = 0;
int luminosidadPorcentaje = 0;
unsigned long ultimaLectura = 0;
bool servidorIniciado = false;

void responderPagina() {
  String pagina = R"rawliteral(
<!DOCTYPE html>
<html lang="es">
<head>
  <meta charset="UTF-8">
  <meta http-equiv="refresh" content="1">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>Monitor de luminosidad</title>
  <style>
    body { font-family: Arial, sans-serif; text-align: center; margin: 3rem auto; }
    main { max-width: 540px; margin: auto; padding: 2rem; border: 1px solid #ccc; border-radius: 12px; }
    .valor { font-size: 1.4rem; color: #0755a5; }
  </style>
</head>
<body>
  <main>
    <h1>Monitor de luminosidad</h1>
    <p>Lectura analógica (GPIO 34):</p>
    <p class="valor"><strong>)rawliteral";

  pagina += String(lecturaAnalogica);
  pagina += R"rawliteral(</strong></p>
    <p>Luminosidad simulada:</p>
    <p class="valor"><strong>)rawliteral";

  pagina += String(luminosidadPorcentaje);
  pagina += R"rawliteral( %</strong></p>
    <p>La página se actualiza cada segundo.</p>
  </main>
</body>
</html>
)rawliteral";

  servidor.send(200, "text/html; charset=utf-8", pagina);
}
}  // namespace

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);

  servidor.on("/", HTTP_GET, responderPagina);
  WiFi.mode(WIFI_STA);
  WiFi.begin("Wokwi-GUEST", "", 6);

  Serial.println("Monitor de luminosidad iniciado");
  Serial.println("Conectando a Wokwi-GUEST; las lecturas Serial funcionan mientras tanto.");
}

void loop() {
  if (WiFi.status() == WL_CONNECTED && !servidorIniciado) {
    servidor.begin();
    servidorIniciado = true;
    Serial.println("Wi-Fi conectado");
    Serial.print("IP del ESP32: ");
    Serial.println(WiFi.localIP());
    Serial.println("Panel local: http://localhost:8180");
  }

  if (servidorIniciado) {
    servidor.handleClient();
  }

  const unsigned long ahora = millis();
  if (ahora - ultimaLectura >= INTERVALO_LECTURA_MS) {
    ultimaLectura = ahora;
    lecturaAnalogica = analogRead(PIN_LUMINOSIDAD);
    luminosidadPorcentaje = map(lecturaAnalogica, 0, 4095, 0, 100);

    Serial.print("Lectura ADC: ");
    Serial.print(lecturaAnalogica);
    Serial.print(" | Luminosidad simulada: ");
    Serial.print(luminosidadPorcentaje);
    Serial.println("%");
  }

  delay(5);
}
