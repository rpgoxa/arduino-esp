#include <WiFi.h>
#include <PubSubClient.h>
const char* ssid     = "ADSRM";       
const char* password = "a1d2s3r4m5";   
const char* mqttServer = "broker.hivemq.com"; 
const uint16_t mqttPort = 1883;  
const char* mqttTopicSub = "classroom/led";
const char* mqttTopicPub = "classroom/led/status"; 
const int ledPin = 2;
const int ledPin1 = 1; 
WiFiClient espWifiClient;
PubSubClient client(espWifiClient);
String makeClientId() {
  String id = "ESP32Client-";
  id += String(random(0xffff), HEX);
  return id;
}
void mqttCallback(char* topic, byte* payload, unsigned int length) {
  String msg;
  for (unsigned int i = 0; i < length; i++) {
    msg += (char)payload[i];
  }
  Serial.print("Message arrived [");
  Serial.print(topic);
  Serial.print("] : ");
  Serial.println(msg);
  msg.trim();
  msg.toUpperCase();
  if (msg == "ON" || msg == "1" ) {
    digitalWrite(ledPin, HIGH);
    client.publish(mqttTopicPub, "ON", true); 
    Serial.println("LED -> ON");
  } else if (msg == "OFF" || msg == "0") {
    digitalWrite(ledPin, LOW);
    client.publish(mqttTopicPub, "OFF", true); 
    Serial.println("LED -> OFF");
  } else {
    Serial.println("Unknown command");
  }
}
void connectWiFi() {
  Serial.print("Connecting to WiFi ");
  Serial.print(ssid);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.println("WiFi connected. IP: ");
  Serial.println(WiFi.localIP());
}
void connectMQTT() {
  while (!client.connected()) {
    Serial.print("Connecting to MQTT broker...");
    String clientId = makeClientId();
    if (client.connect(clientId.c_str())) {
      Serial.println("connected");
      if (client.subscribe(mqttTopicSub)) {
        Serial.print("Subscribed to topic: ");
        Serial.println(mqttTopicSub);
      } else {
        Serial.println("Subscribe failed");
      }
      client.publish(mqttTopicPub, "ESP_CONNECTED", true);
    } else {
      Serial.print("failed, rc=");
      Serial.print(client.state());
      Serial.println(" try again in 2 seconds");
      delay(2000);
    }
  }
}
void setup() {
  Serial.begin(115200);
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);
  connectWiFi();
  client.setServer(mqttServer, mqttPort);
  client.setCallback(mqttCallback);
  randomSeed(micros());
}
void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    connectWiFi();
  }
  if (!client.connected()) {
    connectMQTT();
  }
  client.loop();
}
