#include <Arduino.h>
#include <ESP8266WiFi.h>



WiFiServer server(12345);

void setup() {
  Serial.begin(115200);

  // Configura o ESP como Access Point
  WiFi.softAP("ESP8266_AP", "12345678");  // Nome da rede e senha
  IPAddress IP = WiFi.softAPIP();
  Serial.print("IP do ESP (AP): ");
  Serial.println(IP);

  server.begin();
}

void loop() {
  WiFiClient client = server.available();
  if (client) {
    Serial.println("Cliente conectado");
    while (client.connected()) {
      if (client.available()) {
        String msg = client.readStringUntil('\n');
        Serial.println("Recebido: " + msg);
        client.print("Ack: ");
        client.println(msg);
      }
    }
    client.stop();
    Serial.println("Cliente desconectado");
  }
}
