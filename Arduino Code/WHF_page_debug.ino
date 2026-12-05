// This code works if the fan controller html and the graphic files for that html code are loaded via ctrl-shift P "upload LittleFS..."

#include <WiFi.h>
#include <WebServer.h>
#include <LittleFS.h>
#include <HTTPClient.h>
#include <Wire.h>
#include "HT_SSD1306Wire.h"

// Initialize display using V3's predefined OLED pins
SSD1306Wire factory_display(0x3c, 500000, SDA_OLED, SCL_OLED, GEOMETRY_128_64, RST_OLED);

const int PRG_PIN = 0; // Onboard PRG button is GPIO0
const unsigned long LONG_PRESS_MS = 800; // Hold time for long press

// Button state tracking
bool lastButtonState = HIGH;
unsigned long pressStartTime = 0;
bool longPressTriggered = false;


const char* ssid = "2320 Oak Park Ave";
const char* password = "lost1234";
const char* fan_ip = "http://192.168.1.155";

WebServer server(80);


// --- Auto Cool Mode Variables ---
bool autoCoolMode = false;
unsigned long lastAutoCheck = 0;
const unsigned long checkInterval = 60000; // Check every 60 seconds (60000 ms)

// extractValue() takes a string along with start and stop tags and returns a float
float extractValue(String data, String startTag, String endTag) {
  int startIndex = data.indexOf(startTag);
  if (startIndex == -1) return -999.0; // Tag not found
  startIndex += startTag.length();
  
  int endIndex = data.indexOf(endTag, startIndex);
  if (endIndex == -1) return -999.0;
  
  String valStr = data.substring(startIndex, endIndex);
  return valStr.toFloat();
}

// Sends a command or status query to the fan controller and returns the raw XML/text response
String sendFanRequest(String queryParams, int &httpCodeOut) {
  HTTPClient http;
  String targetUrl = String(fan_ip) + "/fanspd.cgi";
  if (queryParams.length() > 0) {
    targetUrl += "?" + queryParams;
  }

  Serial.println("Requesting URL: " + targetUrl);
  http.begin(targetUrl);
  http.setTimeout(3000);
  
  httpCodeOut = http.GET();
  Serial.println("HTTP Response Code: " + String(httpCodeOut));

  String payload = "";
  if (httpCodeOut == HTTP_CODE_OK) {
    payload = http.getString();
  }
  http.end();
  return payload;
}

// Background temperature check when Auto Cool Mode is enabled
// If the fan is off, when Auto Cool Mode is set,
// fan will turn on low when outside air temperature drops below inside air temp.
// If the fan is on, when Auto Cool Mode is set,
// fan will turn off when outside air temperature rises above inside air temp.

void runAutoTempCheck() {
  int httpCode = 0;
  String payload = sendFanRequest("", httpCode); // Poll current status

  if (httpCode != HTTP_CODE_OK) {
    Serial.println("Auto Mode: Failed to reach fan controller.");
    return;
  }

  int house_temp  = extractValue(payload, "<house_temp>", "</house_temp>");
  int oa_temp     = extractValue(payload, "<oa_temp>", "</oa_temp>");
  int current_spd = extractValue(payload, "<fanspd>", "</fanspd>");

  Serial.printf("Auto Mode Check -> Room: %.1f, Outside: %.1f, Speed: %.0f\n", house_temp, oa_temp, current_spd);

  if (oa_temp != -999.0 && house_temp != -999.0 && autoCoolMode) {
    // Turn fan ON if outside is cooler than inside (and fan is currently off)
    if (oa_temp < house_temp && current_spd == 0) {
      Serial.println("Auto Mode: Outside is cooler than room. Sending dir=1 (Fan ON).");
      int cmdCode = 0;
      sendFanRequest("dir=1", cmdCode);
      autoCoolMode = 0;
    } 
    // Stop fan if outside is equal to or warmer than inside (and fan is running)
    else if (oa_temp >= house_temp && current_spd > 0) {
      Serial.println("Auto Mode: Outside is warmer than room. Sending dir=4 (Fan STOP).");
      int cmdCode = 0;
      sendFanRequest("dir=4", cmdCode);
      autoCoolMode = 0;
    }
  }
  
  factory_display.clear();

  factory_display.drawString(0, 0, "Auto Cool " + String(autoCoolMode ? "ON" : "OFF"));
  factory_display.drawString(0, 20, "Inside T=" + String(house_temp));
  factory_display.drawString(0, 40, "Outside T=" + String(oa_temp));

  factory_display.display();
}

// Endpoint for the HTML toggle button (/auto and /auto?enable=1 or 0)
void handleAutoMode() {
  if (server.hasArg("enable")) {
    autoCoolMode = (server.arg("enable") == "1");
    Serial.println("Auto Cool Mode set to: " + String(autoCoolMode ? "ON" : "OFF"));
    
    // Run an immediate check as soon as the user turns Auto Mode ON
    if (autoCoolMode) {
      lastAutoCheck = millis();
      runAutoTempCheck();
    }
  }
  server.send(200, "text/plain", autoCoolMode ? "1" : "0");
}


// Proxy handler for normal webpage button clicks
void handleCgi() {
  String queryParams = "";
  if (server.args() > 0) {
    for (int i = 0; i < server.args(); i++) {
      if (i > 0) queryParams += "&";
      queryParams += server.argName(i) + "=" + server.arg(i);
    }
  }

  int httpCode = 0;
  String payload = sendFanRequest(queryParams, httpCode);

  if (httpCode == HTTP_CODE_OK) {
    Serial.println("data from fan controller - START");
    Serial.println(payload);
    Serial.println("data from fan controller - END");
    server.send(200, "text/plain", payload);
  } else {
    String errorMsg = "Fan controller error: " + String(httpCode);
    Serial.println(errorMsg);
    server.send(502, "text/plain", errorMsg);
  }
}

void setup() {
  // Power on the OLED display via Vext (active LOW on V3)
  pinMode(Vext, OUTPUT);
  digitalWrite(Vext, LOW);
  delay(100);
  
  pinMode(PRG_PIN, INPUT_PULLUP);

  // Initialize and clear the screen
  factory_display.init();
  factory_display.clear();
  factory_display.setFont(ArialMT_Plain_16);
  
  

  Serial.begin(115200);
  if (!LittleFS.begin(true)) {
    Serial.println("LittleFS Mount Failed");
    return;
  }

  WiFi.mode(WIFI_STA);
  WiFi.disconnect(true);
  delay(100);
  WiFi.begin(ssid, password);
  WiFi.setTxPower(WIFI_POWER_8_5dBm);

  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.print("Status: ");
    Serial.println(WiFi.status());
  }
  // Write text to the buffer and push it to the display
 
  factory_display.drawString(0, 0, "Initializing");
  factory_display.drawString(0, 20, WiFi.localIP().toString());
  factory_display.drawString(0, 40, String(ssid));

  factory_display.display();

  Serial.println("\nReady! Open: http://" + WiFi.localIP().toString());
  
  server.on("/auto", handleAutoMode);
  server.on("/fanspd.cgi", handleCgi);
  server.serveStatic("/", LittleFS, "/index.html");
  server.serveStatic("/", LittleFS, "/");
  server.begin();
 
}

void loop() {

  server.handleClient();

  bool currentButtonState = digitalRead(PRG_PIN);
  // 1. Button just pressed down
  if (lastButtonState == HIGH && currentButtonState == LOW) {
    pressStartTime = millis();
    longPressTriggered = false;
    delay(20); // Simple debounce
  }

  // 2. Button is currently being held down
  if (currentButtonState == LOW && !longPressTriggered) {
    if (millis() - pressStartTime >= LONG_PRESS_MS) {
      // LONG PRESS ACTION: Toggle mode on the selected line
      autoCoolMode = 1;
      longPressTriggered = true;
    }
  }

   // 3. Button just released
  if (lastButtonState == LOW && currentButtonState == HIGH) {
    if (!longPressTriggered && (millis() - pressStartTime > 30)) {
      // SHORT PRESS ACTION: 
      runAutoTempCheck();
    }
    delay(20); // Simple debounce
  }

  lastButtonState = currentButtonState; 

  if ((millis() - lastAutoCheck >= checkInterval) && autoCoolMode) {
    lastAutoCheck = millis();
    runAutoTempCheck();
  }
}
