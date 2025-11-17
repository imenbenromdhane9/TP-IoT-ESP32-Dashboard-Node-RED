#include <WiFi.h>       
#include <PubSubClient.h>
#include "DHT.h"

#define DHTPIN 25           
#define DHTTYPE DHT11         

const char* ssid = "";
const char* password = "";
const char* mqtt_server = "";
WiFiClient espClient;
PubSubClient client(espClient);
DHT dht(DHTPIN, DHTTYPE);

unsigned long lastMsg = 0;
char msg[50];

void setup_wifi() {
  delay(10);
  Serial.println();
  Serial.print("Connexion à ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("WiFi connecté");
  Serial.print("Adresse IP: ");
  Serial.println(WiFi.localIP());
}

void reconnect() {
  while (!client.connected()) {
    Serial.print("Connexion au broker MQTT...");
    if (client.connect("ESP8266_DHT11")) {
      Serial.println("connecté");
    } else {
      Serial.print("Échec, code erreur: ");
      Serial.print(client.state());
      Serial.println(" nouvelle tentative dans 5s");
      delay(5000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  dht.begin();
  setup_wifi();
  client.setServer(mqtt_server, 1883);
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();

  unsigned long now = millis();
  if (now - lastMsg > 5000) {
    lastMsg = now;

    float t = dht.readTemperature();
    float h = dht.readHumidity();

    if (isnan(t) || isnan(h)) {
      Serial.println("Erreur de lecture du capteur DHT !");
      return;
    }

    Serial.print("Température: ");
    Serial.print(t);
    Serial.print(" °C, Humidité: ");
    Serial.print(h);
    Serial.println(" %");

    snprintf(msg, 50, "{\"temperature\": %.2f, \"humidite\": %.2f}", t, h);
    client.publish("maison/salon/dht11", msg);
  }
}
