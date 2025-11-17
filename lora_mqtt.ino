#include <WiFi.h>
#include <PubSubClient.h>

#define LEDPIN 1

const char* ssid = "";
const char* password = "";
const char* mqtt_server = "";

WiFiClient espClient;
PubSubClient client(espClient);

void callback(char* topic, byte* payload, unsigned int length) {
  String msg;
  for (int i = 0; i < length; i++) {
    msg += (char)payload[i];
  }
  
  int start = msg.indexOf("temperature\":") + 13;
  int end = msg.indexOf(",", start);
  float temp = msg.substring(start, end).toFloat();

  if (temp > 30.0) digitalWrite(LEDPIN, HIGH);
  else digitalWrite(LEDPIN, LOW);

  Serial.print("Temp reçue: ");
  Serial.println(temp);
}

void reconnect() {
  while (!client.connected()) {
    if (client.connect("ESP32_LED")) {
      client.subscribe("maison/salon/dht11");
    } else {
      delay(5000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(LEDPIN, OUTPUT);

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) delay(500);

  client.setServer(mqtt_server, 1883);
  client.setCallback(callback);
}

void loop() {
  if (!client.connected()) reconnect();
  client.loop();
}
