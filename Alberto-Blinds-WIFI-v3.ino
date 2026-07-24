String version = "3.4 (Better HomeKit)"; //Version Number
//String version = "3.3 (Command via Serial)";

// Load libraries
#include <ESP8266WiFi.h>
#include <Servo.h>

//OTA Updates libraries
#include <ArduinoOTA.h>

//Network credentials
const char* ssid     = "IoT-CKLA";
const char* password = "9509161406";

//Set new device name to appear to public
String newHostname = "ESPBedroom";

// Set web server port number to 80
WiFiServer server1(80);

// Variable to store the HTTP request
String header;

//Declare Variables
Servo servo1;          //D0
int relay1 = 0;       //D3

//Variable to store the current output state
String state = "Closed-OFF";

//Positions
int cl = 0;
int op = 180;
int hold = 89;

// Assign output variables to GPIO pins
const int output1 = 4;

// Current time
unsigned long currentTime = millis();
// Previous time
unsigned long previousTime = 0; 
// Define timeout time in milliseconds (example: 2000ms = 2s)
const long timeoutTime = 2000;

bool wifiEnabled = true;
unsigned long lastWifiAttempt = 0;
const unsigned long wifiRetryInterval = 10000; // try every 10s
String wifiStarted = "false";

void tryWiFiConnect() {
  if (WiFi.status() != WL_CONNECTED) {
    WiFi.softAPdisconnect (true);    //Stop brodcasting access point
    Serial.print("Trying to connect to Wi-Fi: ");
    Serial.println(ssid);
    WiFi.begin(ssid, password);
  }
}

void setup() {
  servo1.attach(16); //D0
  Serial.begin(115200);
  pinMode(relay1, OUTPUT);
  digitalWrite(relay1, LOW);
  servo1.write(hold);
  
  // start Wi-Fi connection attempt
  tryWiFiConnect();
  lastWifiAttempt = millis();

  //name that appears when connecting
  ArduinoOTA.setHostname("Bedroom-Blinds");

  //set password
  ArduinoOTA.setPassword("bedblinds");

  ArduinoOTA.onStart([]() {
      String type;
      if (ArduinoOTA.getCommand() == U_FLASH) {
        type = "sketch";
      } else { // U_FS
        type = "filesystem";
      }
  
      Serial.println("Start updating " + type);
    });
    ArduinoOTA.onEnd([]() {
      Serial.println("\nEnd");
    });
    ArduinoOTA.onProgress([](unsigned int progress, unsigned int total) {
      Serial.printf("Progress: %u%%\r", (progress / (total / 100)));
    });
    ArduinoOTA.onError([](ota_error_t error) {
      Serial.printf("Error[%u]: ", error);
      if (error == OTA_AUTH_ERROR) {
        Serial.println("Auth Failed");
      } else if (error == OTA_BEGIN_ERROR) {
        Serial.println("Begin Failed");
      } else if (error == OTA_CONNECT_ERROR) {
        Serial.println("Connect Failed");
      } else if (error == OTA_RECEIVE_ERROR) {
        Serial.println("Receive Failed");
      } else if (error == OTA_END_ERROR) {
        Serial.println("End Failed");
      }
    });
}

const long servoOpen = 9000;
const long servoClose = 9000;

void BlindsOpen() {
  state = "Opened-ON";
  Serial.println("Blinds Opening...");
  delay(200);
  digitalWrite(relay1, HIGH);
  delay(200);
  servo1.write(op);
  delay(servoOpen);
  servo1.write(hold);
  delay(200);
  digitalWrite(relay1, LOW);
  delay(500);
}
void BlindsClose() {
  state = "Closed-OFF";
  Serial.println("Blinds Closing...");
  delay(200);
  digitalWrite(relay1, HIGH);
  delay(200);
  servo1.write(cl);
  delay(servoClose);
  servo1.write(hold);
  delay(200);
  digitalWrite(relay1, LOW);
  delay(500);
}
void NudgeOpen() {
  Serial.println("Nudge Opening...");
  delay(200);
  digitalWrite(relay1, HIGH);
  delay(200);
  servo1.write(op);
  delay(1000);
  servo1.write(hold);
  delay(200);
  digitalWrite(relay1, LOW);
  delay(500);
}
void NudgeClose() {
  Serial.println("Nudge Closing...");
  delay(200);
  digitalWrite(relay1, HIGH);
  delay(200);
  servo1.write(cl);
  delay(1000);
  servo1.write(hold);
  delay(200);
  digitalWrite(relay1, LOW);
  delay(500);
}
void loop(){
  // ---- handle Wi-Fi reconnect ----
  if (wifiEnabled && WiFi.status() != WL_CONNECTED) {
    if (millis() - lastWifiAttempt >= wifiRetryInterval) {
      tryWiFiConnect();
      lastWifiAttempt = millis();
    }
  }
  // Run once when Wi-Fi actually connects
  if (WiFi.status() == WL_CONNECTED && wifiStarted == "false") {
    ArduinoOTA.begin();
    server1.begin();
    Serial.println("");
    Serial.println("Ready");
    Serial.print("IP address: ");
    Serial.println(WiFi.localIP());
    wifiStarted = "true"; // prevent running again
    delay(500);
  }
  // ---- handle OTA only if Wi-Fi is connected ----
  // Keep OTA alive
  if (wifiStarted == "true") {
    ArduinoOTA.handle();
  }

      // ---- always check Serial input ----
  if (Serial.available()) {
    String command = Serial.readStringUntil('\n');
    command.trim();
    if (command == "open") {
      if (state == "Closed-OFF") {
        BlindsOpen();
      }
      command = "";
    } 
    else if (command == "close") {
      if (state == "Opened-ON") {
        BlindsClose();
      }
      command = "";
    } 
    else if (command == "nudgeopen") {
      NudgeOpen();
      command = "";
    } 
    else if (command == "nudgeclose") {
      NudgeClose();
      command = "";
    } 
    else if (command == "sync") {
      if (state == "Closed-OFF"){
        state = "Opened-ON";
        command = "";
        Serial.println(state);
      }
      else if (state == "Opened-ON"){
        state = "Closed-OFF";
        command = "";
        Serial.println(state);
      }
    }
  }

  
  // Listen for incoming clients
  WiFiClient client = server1.available(); 

  if (client) {                             // If a new client connects,
    Serial.println("New Client.");          // print a message out in the serial port
    String currentLine = "";                // make a String to hold incoming data from the client
    currentTime = millis();
    previousTime = currentTime;
    while (client.connected() && currentTime - previousTime <= timeoutTime) { // loop while the client's connected
      currentTime = millis();         
      if (client.available()) {             // if there's bytes to read from the client,
        char c = client.read();             // read a byte, then
        Serial.write(c);                    // print it out the serial monitor
        header += c;
        if (c == '\n') {                    // if the byte is a newline character
          // if the current line is blank, you got two newline characters in a row.
          // that's the end of the client HTTP request, so send a response:
          if (currentLine.length() == 0) {
            // HTTP headers always start with a response code (e.g. HTTP/1.1 200 OK)
            // and a content-type so the client knows what's coming, then a blank line:
            client.println("HTTP/1.1 200 OK");
            client.println("Content-type:text/html");
            client.println("Connection: close");
            client.println();

            // Changes the blinds to open or close
            if (header.indexOf("GET /open") >= 0) { //when open pressed, open blinds
              if (state == "Closed-OFF") {
                BlindsOpen();
              }
            } 
            else if (header.indexOf("GET /close") >= 0) { //when closed pressed, close blinds
              if (state == "Opened-ON"){
                BlindsClose();
              }
            }


            // NUDGE blinds #1 ONLY to open or close
            if (header.indexOf("GET /nudge/open") >= 0) { //when open pressed, open blinds nudge
                NudgeOpen();
            } 
            else if (header.indexOf("GET /nudge/close") >= 0) { //when closed pressed, close blinds nudge
                NudgeClose();
            }


            
            else if (header.indexOf("GET /sync") >= 0){
              if (state == "Closed-OFF"){
                state = "Opened-ON";
              }
              else if (state == "Opened-ON"){
                state = "Closed-OFF";
              }
            }
            
            else {
              servo1.write(hold);
            }
            
            // Display the HTML web page
            client.println("<!DOCTYPE html><html>");
            client.println("<head><meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">");
            client.println("<link rel=\"icon\" href=\"data:,\">");
            // CSS to style the on/off buttons
            client.println("<style>html { font-family: Helvetica; display: inline-block; margin: 0px auto; text-align: center; background-color: LightBlue;}");
            client.println(".openClose {background-color: #77878A; border-radius: 12px; border: none; color: white; text-decoration: none; width: 175px; height: 80px; font-size: 20px; box-shadow: 0 9px #999;}");
            client.println(".openClose:active {background-color: #77878A; box-shadow: 0 5px #666; transform: translateY(4px);}");
            client.println(".darker {background-color: #3d4446;}</style></head>");
            client.println("<body><h1>Bedroom Blinds</h1>");

            // Display current version
            client.println("<p>Version: " + version + "</p>");
               
            // Display current state, and ON/OFF buttons  
            client.println("<p>Blinds - Currenty " + state + "</p>");    
                                    
            // Display OPEN/CLOSE buttons
            client.println("<p><a href=\"/open\"><button class='openClose'>OPEN Blinds</button></a><a href=\"/close\"><button class='openClose'>CLOSE Blinds</button></a></p>");

            client.println("<p><a href=\"/nudge/open\"><button class='openClose'>Nudge OPEN</button></a><a href=\"/nudge/close\"><button class='openClose'>Nudge CLOSE</button></a></p>");
            
            client.println("<p><a href=\"/sync\"><button class='openClose'>Sync</button></a></p>");
            
            client.println("</body></html>");
            
            // The HTTP response ends with another blank line
            client.println();
            // Break out of the while loop
            break;
          } else { // if you got a newline, then clear currentLine
            currentLine = "";
          }
        } else if (c != '\r') {  // if you got anything else but a carriage return character,
          currentLine += c;      // add it to the end of the currentLine
        }
      }
    }
    // Clear the header variable
    header = "";
    // Close the connection
    client.stop();
    Serial.println("Client disconnected.");
    Serial.println("");
  }
}
