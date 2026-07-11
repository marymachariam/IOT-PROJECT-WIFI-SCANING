#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>

WebServer server(80);

const int led = 2;          
int blinkInterval = 500;      
unsigned long previousMillis = 0; 
bool ledState = LOW;

const char* SSID = "ANITAB LAB";
const char* Pass = "Akirachix@2011";

String Page() {
  int scanResult = WiFi.scanComplete();
  String networkList = "";

  if (scanResult == WIFI_SCAN_RUNNING) {
    networkList = "<p style='color:#7f8c8d; font-style:italic;'> Scanning networks...............</p>";
  } 
  else if (scanResult > 0) {
    for (int i = 0; i < scanResult; i++) {
      networkList += "<div style='padding:10px 0; border-bottom:1px solid #f1f2f6; display:flex; justify-content:space-between;'>"
                     "<span>🔹 <strong>" + WiFi.SSID(i) + "</strong></span>"
                     "<span style='color:#e67e22;'>" + String(WiFi.RSSI(i)) + " dBm</span>"
                     "</div>";
    }
    WiFi.scanDelete();
    WiFi.scanNetworks(true, false); 
  } 
  else {
    networkList = "<p style='color:#95a5a6;'>No networks discovered yet. Scanning...</p>";
    WiFi.scanNetworks(true, false); 
  }
  return "<!DOCTYPE html><html><head><title>ESP32 Dashboard</title>"
         "<meta name='viewport' content='width=device-width, initial-scale=1.0'>"
         "<style>"
         "body{font-family:-apple-system,BlinkMacSystemFont,'Segoe UI',Roboto,sans-serif; background:#f1f2f6; margin:0; padding:20px; color:#2c3e50; display:flex; flex-direction:column; align-items:center;}"
         "h1{margin: 20px 0; font-size:28px; color:#2c3e50; text-align:center;}"
         ".card{background:#ffffff; border-radius:12px; box-shadow:0 8px 16px rgba(0,0,0,0.06); padding:24px; margin-bottom:20px; width:100%; max-width:460px; box-sizing:border-box; border: 1px solid #e2e8f0;}"
         "h3{margin-top:0; margin-bottom:16px; color:#34495e; font-size:18px; border-bottom:3px solid #3498db; padding-bottom:8px; display:inline-block;}"
         ".scroll-box{max-height:220px; overflow-y:auto; padding-right:5px;}"
         "input[type='number']{padding:10px; width:110px; border:1px solid #cbd5e1; border-radius:6px; font-size:16px; outline:none; transition:0.2s;}"
         "input[type='number']:focus{border-color:#3498db;}"
         "input[type='submit']{padding:10px 20px; background:#3498db; color:#ffffff; border:none; border-radius:6px; cursor:pointer; font-size:16px; font-weight:bold; margin-left:8px; transition:background 0.2s;}"
         "input[type='submit']:hover{background:#2980b9;}"
         "</style></head><body>"
         
         "<h1>ESP32 Control Panel</h1>"
         
         "<!-- CARD A: Wi-Fi Scanner Output -->"
         "<div class='card'>"
         "<h3>Card A: Scanned Networks</h3>"
         "<div class='scroll-box'>" + networkList + "</div>"
         "</div>"
         
         "<!-- CARD B: Blink Interval Control Form -->"
         "<div class='card'>"
         "<h3 Card B: LED Control</h3>"
         "<p style='font-size:15px; margin-bottom:18px;'>Active Blink Rate Delay: <strong style='color:#e74c3c; font-size:17px;'>" + String(blinkInterval) + " ms</strong></p>"
         "<form action='/set-delay' method='GET'>"
         "<input type='number' name='ms' min='50' max='10000' value='" + String(blinkInterval) + "' required> "
         "<input type='submit' value='Update Rate'>"
         "</form>"
         "</div>"
         
         "</body></html>";
}

void handleRoot() {
  server.send(200, "text/html", Page());
}

void handleSetDelay() {
  if (server.hasArg("ms")) {
    blinkInterval = server.arg("ms").toInt();
    
    if (blinkInterval < 50) {
      blinkInterval = 50; 
    }
  }

  server.sendHeader("Location", "/");
  server.send(303);
}

void setup() {
  Serial.begin(115200);
  pinMode(led, OUTPUT);
  
  WiFi.mode(WIFI_AP_STA);
  WiFi.softAP(SSID, Pass);
  
  Serial.println("\n--- ESP32 Web Server Initialized ---");
  Serial.print("Local Network SSID: "); Serial.println(SSID);
  Serial.print("Access Dashboard URL: http://"); Serial.println(WiFi.softAPIP());
  
  WiFi.scanNetworks(true, false);

  server.on("/", handleRoot);
  server.on("/set-delay", handleSetDelay);
  
  server.begin();
}

void loop() {
  server.handleClient();

  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis >= (unsigned long)blinkInterval) {
    previousMillis = currentMillis;
    ledState = !ledState;
    digitalWrite(led, ledState);
  }
}
