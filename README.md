# Grupo 6 — Monitor de luminosidad con panel web local

Proyecto de laboratorio con ESP32, PlatformIO y Wokwi. El potenciómetro representa un sensor de luminosidad variable. La lectura analógica y un porcentaje de referencia aparecen por Serial; cuando la red simulada está disponible, también se muestran en una página web local.

## Archivos

- `platformio.ini`: configuración de PlatformIO para ESP32 Dev Module y Arduino.
- `src/main.cpp`: lectura analógica, salida Serial, conexión Wi-Fi y servidor web.
- `diagram.json`: ESP32 y potenciómetro conectados en Wokwi.
- `wokwi.toml`: firmware para Wokwi y reenvío web a `localhost:8180`.

## Preparación y ejecución

1. Abre esta carpeta en Visual Studio Code.
2. Instala las extensiones **PlatformIO IDE** y **Wokwi for VS Code**. Activa la licencia de Wokwi desde la paleta de comandos de VS Code si te lo solicita.
3. Espera a que PlatformIO instale el entorno de ESP32. En PlatformIO, ejecuta **Build** para compilar el proyecto.
4. Con la compilación terminada, abre la paleta de comandos (`Ctrl+Shift+P` o `F1`) y ejecuta **Wokwi: Start Simulator**.
5. Abre el monitor Serial a **115200 baudios**. Mueve el potenciómetro: debe cambiar la lectura ADC y el porcentaje aproximadamente cada segundo.
6. Si el simulador se conecta a `Wokwi-GUEST`, abre `http://localhost:8180` para ver el panel web. La página se actualiza cada segundo.

## Evidencias sugeridas

1. **Circuito:** ESP32, potenciómetro y conexiones visibles en Wokwi.
2. **Serial:** monitor a 115200 baudios con varias lecturas y porcentajes; toma una captura con el potenciómetro cerca del mínimo y otra cerca del máximo.
3. **Panel web:** navegador en `http://localhost:8180` mostrando la lectura y el porcentaje.

La lectura por Serial no depende de que el Wi-Fi conecte. El porcentaje es una escala de referencia de 0 a 100, no una medición física en lux. En Wokwi el potenciómetro es el componente simulado indicado por la consigna.

