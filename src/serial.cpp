#include <Arduino.h>
#include <WiFi.h>  // <- Biblioteca correta para ESP32

WiFiServer server(12345);  // Porta do servidor

void setup() {
  Serial.begin(115200);

  // Inicia o ESP32 como Access Point
  WiFi.softAP("ESP32_AP", "12345678");

  IPAddress IP = WiFi.softAPIP();
  Serial.print("IP do ESP32 (AP): ");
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



// #include <Arduino.h>

// void setup() {
//   Serial.begin(115200);
// }

// void loop() {
//   char c = Serial.read();
//    while (Serial.available()){
//      Serial.print("Temos Informacoes disponives");
//      Serial.println(c);
//    }
// }
