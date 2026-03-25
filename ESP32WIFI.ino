/*#include <WiFi.h>
#include <HTTPClient.h>

// Wi-Fi do servidor (Access Point)
const char* ssid = "ESP32_AP";
const char* password = "12345678";
const char* serverIP = "192.168.4.1";  // IP do servidor

unsigned long intervaloEnvio = 2000;   // tempo entre envios (ms)
unsigned long ultimoEnvio = 0;

void setup() {
  Serial.begin(115200);

  WiFi.begin(ssid, password);
  Serial.println("Conectando-se ao servidor...");
  while (WiFi.status() != WL_CONNECTED) {
    delay(100);
    Serial.print(".");
  }
  Serial.println("\nConectado!");
}

void loop() {
  unsigned long agora = millis();
  if (agora - ultimoEnvio >= intervaloEnvio) {
    ultimoEnvio = agora;

    // === Simulação dos sensores ===
    float v1 = analogRead(34) * (3.3 / 4095.0);  // Substitua com conversão adequada
    float v2 = analogRead(35) * (3.3 / 4095.0);
    float v3 = analogRead(32) * (3.3 / 4095.0);
    float i1 = analogRead(33) * (3.3 / 4095.0);
    float i2 = analogRead(25) * (3.3 / 4095.0);
    int rpm = analogRead(26);  // Exemplo simples. RPM geralmente usa interrupção!

    if (WiFi.status() == WL_CONNECTED) {
      HTTPClient http;
      String url = "http://" + String(serverIP) + "/dados";
      http.begin(url);
      http.addHeader("Content-Type", "application/x-www-form-urlencoded");

      // Monta os dados no formato URL-encoded
      String postData = "v1=" + String(v1, 2) +
                        "&v2=" + String(v2, 2) +
                        "&v3=" + String(v3, 2) +
                        "&i1=" + String(i1, 2) +
                        "&i2=" + String(i2, 2) +
                        "&rpm=" + String(rpm);

      int httpResponseCode = http.POST(postData);

      if (httpResponseCode > 0) {
        String resposta = http.getString();
        Serial.println("Servidor respondeu: " + resposta);
      } else {
        Serial.println("Erro HTTP: " + String(httpResponseCode));
      }

      http.end();
    } else {
      Serial.println("WiFi desconectado.");
    }
  }

  // Aqui você pode continuar executando leituras ou outras tarefas
}
*/