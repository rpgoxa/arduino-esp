

#include <WebServer.h>

#include <WiFi.h>

const char* ssid = "EB-3";
const char* password = "eb123456";

WebServer server(80);

void setup() {

  pinMode(2, OUTPUT);
  Serial.begin(115200);
  WiFi.begin(ssid, password);

  Serial.print("Connecting");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500); Serial.print(".");
  }
Serial.println("\nConected!");
Serial.println(WiFi.localIP());


server.on("/",[]()){

  server.send(200, "text/html", "<h1>Smart LED Control</h1><a href= '/on'>Turn ON</a><br><a herf='/off'>Turn OFF</a>");
  
});

server.on("/on", []()

  digitalWrite(2, HIGH);
  server.send(200, "text/html", "LED is ON");
    

);
server.on("/off", []()

  digitalWrite(2, LOW);
  server.send(200, "text/html", "LED is OFF");
    


});


server.begin();

}





void loop(){


  sevrer.handleClient();
  
  
  
  
  
  
  }
