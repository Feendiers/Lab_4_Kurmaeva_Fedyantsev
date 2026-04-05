#include <Arduino.h>
#include <WiFi.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>

// Необходимо ввести имя и пароль сети
char ssid[] = "";
char password[] = "";

int iter = 0;

AsyncWebServer server(80);

char web_page[] = "<!DOCTYPE html>"
"<html>"
"<head>"
"<style>"
".inner { text-align: center; display: block; margin: auto; }"
".btn { width: 30%; height: 25px; border-radius: 2px; }"
"</style>"
"<script src=\"https://ajax.googleapis.com/ajax/libs/jquery/3.3.1/jquery.min.js\"></script>"
"<script>"
"function SetLedState(state){"
"  $.get(\"/?ledState=\" + state);"
"}"
"setInterval(function(){"
"  $.get(\"/iter\", function(data){"
"    $('#iterValue').html(data);"
"  });"
"}, 1000);"
"</script>"
"</head>"
"<body>"
"<h1 class=\"inner\">Embedded Systems Programming</h1>"
"<div class=\"inner\">Fedyancev Kurmaeva lab_4</div>"
"<br>"
"<button class=\"inner btn\" onclick=\"SetLedState('ON')\">LED On</button>"
"<br>"
"<button class=\"inner btn\" onclick=\"SetLedState('OFF')\">LED Off</button>"
"<br>"
"<b><div id=\"iterValue\" class=\"inner\"></div></b>"
"</body>"
"</html>";

void on_root(AsyncWebServerRequest* request)
{
  if(request -> hasParam("ledState"))
  {
    if (request -> getParam("ledState") -> value() == "ON")
    {
      digitalWrite(LED_BUILTIN, HIGH);
    }
    else if (request -> getParam("ledState") -> value() == "OFF")
    {
      digitalWrite(LED_BUILTIN, LOW);
    }

    request->send(200);
  }
  else
  {
    request->send_P(200, "text/html", web_page, NULL);
  }
}

void on_iter(AsyncWebServerRequest* request)
{
  char value[8] = {0};
  itoa(iter, value, 10);

  String result = "Current iteration" + String(value);

  request -> send_P(200, "text/plain", result.c_str(), NULL);
}

void setup() {
  Serial.begin(115200);
  
  pinMode(LED_BUILTIN, OUTPUT);

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED){
    Serial.println("Try connected network...\n");
    delay(200);
  }

  Serial.println("\nConnected to network");
  delay(10);

  Serial.printf("Device IP: %s\n", WiFi.localIP().toString());

  server.on("/", HTTP_GET, on_root);
  server.on("/iter", HTTP_GET, on_iter);

  server.begin();
}

void loop() {
  iter ++;
  delay(1000);
}

