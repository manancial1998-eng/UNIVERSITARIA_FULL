#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "ESP32_AP";
const char* password = "12345678";

WebServer server(80);

void handleSensorData() {
  if (server.hasArg("v1") && server.hasArg("v2") && server.hasArg("v3") &&
      server.hasArg("i1") && server.hasArg("i2") && server.hasArg("rpm")) {

    String v1 = server.arg("v1");
    String v2 = server.arg("v2");
    String v3 = server.arg("v3");
    String i1 = server.arg("i1");
    String i2 = server.arg("i2");
    String rpm = server.arg("rpm");

    Serial.println("======== DADOS RECEBIDOS ========");
    Serial.println("V1: " + v1 + " V");
    Serial.println("V2: " + v2 + " V");
    Serial.println("V3: " + v3 + " V");
    Serial.println("I1: " + i1 + " A");
    Serial.println("I2: " + i2 + " A");
    Serial.println("RPM: " + rpm);
    Serial.println("==================================");

    server.send(200, "text/plain", "Dados recebidos com sucesso");
  } else {
    server.send(400, "text/plain", "Parâmetros ausentes");
  }
}

void setup() {
  Serial.begin(115200);
  WiFi.softAP(ssid, password);
  Serial.println("Access Point criado.");
  Serial.print("IP do AP: ");
  Serial.println(WiFi.softAPIP());

  server.on("/dados", HTTP_POST, handleSensorData);
  server.begin();
  Serial.println("Servidor HTTP iniciado.");
}

void loop() {
  server.handleClient();
}
