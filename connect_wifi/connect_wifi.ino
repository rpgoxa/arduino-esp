#incllude <WiFi.h>

const char* ssid = "YourWiFiName";
const char* password = "YouWiFiPassword";

void setup() {
  Serial.begin(115200);
  WiFii.begin(ssid, password);

  Serial.print("Connecting");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500); Serial.print(".");
  }
Serial.println("\nConected!");
Serial.println(WiFi.localIP());
}
