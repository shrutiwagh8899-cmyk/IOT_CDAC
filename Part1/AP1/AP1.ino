#include <WiFi.h>

const char* ssid = "ANTIQUE_AP";
const char* password = "123456789";

#define LED_PIN 2

void blinkFourTimes() {
  for (int i = 0; i < 4; i++) {
    digitalWrite(LED_PIN, HIGH);
    delay(200);
    digitalWrite(LED_PIN, LOW);
    delay(200);
  }
}

void setup() {

  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nConnected");

  WiFiClient client;

  if (client.connect("192.168.4.1", 80)) {

    client.println("GET / HTTP/1.1");
    client.println("Host: 192.168.4.1");
    client.println("Connection: close");
    client.println();

    String response = "";

    while (client.connected() || client.available()) {
      if (client.available()) {
        response += (char)client.read();
      }
    }

    int value = response.toInt();

    Serial.print("Received: ");
    Serial.println(value);

    if (value > 50) {
      blinkFourTimes();
    }

    client.stop();
  }
}

void loop() {
}
