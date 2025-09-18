// Load libraries
#include <ESP8266WiFi.h>
#include <Servo.h>
#include <WiFiUdp.h>

//OTA Updates libraries
#include <ESP8266mDNS.h>
#include <ArduinoOTA.h>

String version = "3.3 (Command via Serial)";

//Network credentials
const char* ssid     = "IoT-CKLA";
const char* password = "9509161406";

//Set new device name to appear to public
String newHostname = "ESPRed";

// Set web server port number to 80
WiFiServer server1(80);

// Variable to store the HTTP request
String header;

//Declare Variables
Servo servo1;          //D0
Servo servo2;          //D1
int relay1 = 14;       //D5
int relay2 = 12;       //D6

//Variable to store the current output state
String Rstate1 = "Closed-OFF";
String Rstate2 = "Closed-OFF";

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
  servo2.attach(5); //D1
  Serial.begin(115200);
  Serial.println("Starting...");
  pinMode(relay1, OUTPUT);
  pinMode(relay2, OUTPUT);
  digitalWrite(relay1, LOW);
  digitalWrite(relay2, LOW);
  servo1.write(hold);
  servo2.write(hold);

  // start Wi-Fi connection attempt
  tryWiFiConnect();
  lastWifiAttempt = millis();

//name that appears when connecting
  ArduinoOTA.setHostname("Red-Blinds");

  //set password
  ArduinoOTA.setPassword("rblinds");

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

const long servo1Open = 13000;
const long servo1Close = 13000;
const long servo2Open = 8500;
const long servo2Close = 9000;

void Ropen() {
  Serial.println("1st blind opening");
  delay(300);
  digitalWrite(relay1, HIGH);
  delay(750);
  servo1.write(op);
  delay(servo1Open);            //Servo1Time
  servo1.write(hold);
  delay(300);
  digitalWrite(relay1, LOW);
  delay(1000);
  Rstate1 = "Opened-ON";
  Serial.println("2nd blind opening");
  digitalWrite(relay2, HIGH);
  delay(750);
  servo2.write(op);
  delay(servo2Open);              //Servo2Time
  servo2.write(hold);
  delay(300);
  digitalWrite(relay2, LOW);
  delay(500);
  Rstate2 = "Opened-ON";
}
void Rclose() {
  Serial.println("1st Blind Closing");
  delay(300);
  digitalWrite(relay1, HIGH);
  delay(750);
  servo1.write(cl);
  delay(servo1Close);            //Servo1Time
  servo1.write(hold);
  delay(250);
  digitalWrite(relay1, LOW);
  delay(1000);
  Rstate1 = "Closed-OFF";
  Serial.println("2nd Blind Closing");
  digitalWrite(relay2, HIGH);
  delay(750);
  servo2.write(cl);
  delay(servo2Close);                  //Servo2Time
  servo2.write(hold);
  delay(250);
  digitalWrite(relay2, LOW);
  delay(100);
  Rstate2 = "Closed-OFF";
}

void Ropen1() {
  Serial.println("1st blind opening");
  delay(300);
  digitalWrite(relay1, HIGH);
  delay(750);
  servo1.write(op);
  delay(servo1Open);            //Servo1Time
  servo1.write(hold);
  delay(300);
  digitalWrite(relay1, LOW);
  delay(1000);
  Rstate1 = "Opened-ON";
}
void Rclose1() {
  Serial.println("1st Blind Closing");
  delay(300);
  digitalWrite(relay1, HIGH);
  delay(750);
  servo1.write(cl);
  delay(servo1Close);            //Servo1Time
  servo1.write(hold);
  delay(250);
  digitalWrite(relay1, LOW);
  delay(1000);
  Rstate1 = "Closed-OFF";
}

void Ropen2() {
  Serial.println("2nd blind opening");
  digitalWrite(relay2, HIGH);
  delay(750);
  servo2.write(op);
  delay(servo2Open);                  //Servo2Time
  servo2.write(hold);
  delay(300);
  digitalWrite(relay2, LOW);
  delay(500);
  Rstate2 = "Opened-ON";
}
void Rclose2() {
  Serial.println("2nd Blind Closing");
  digitalWrite(relay2, HIGH);
  delay(750);
  servo2.write(cl);
  delay(servo2Close);                  //Servo2Time
  servo2.write(hold);
  delay(250);
  digitalWrite(relay2, LOW);
  delay(500);
  Rstate2 = "Closed-OFF";
}

void RNudgeOpen1() {
  Serial.println("1st blind opening NUDGE");
  delay(300);
  digitalWrite(relay1, HIGH);
  delay(750);
  servo1.write(op);
  delay(1000);
  servo1.write(hold);
  delay(300);
  digitalWrite(relay1, LOW);
  delay(500);
}
void RNudgeClose1() {
  Serial.println("1st blind closing NUDGE");
  delay(300);
  digitalWrite(relay1, HIGH);
  delay(750);
  servo1.write(cl);
  delay(1000);
  servo1.write(hold);
  delay(300);
  digitalWrite(relay1, LOW);
  delay(500);
}
void RNudgeOpen2() {
  Serial.println("2nd blind opening NUDGE");
  digitalWrite(relay2, HIGH);
  delay(750);
  servo2.write(op);
  delay(1000);
  servo2.write(hold);
  delay(300);
  digitalWrite(relay2, LOW);
  delay(500);
}
void RNudgeClose2() {
  Serial.println("2nd blind closing NUDGE");
  digitalWrite(relay2, HIGH);
  delay(750);
  servo2.write(cl);
  delay(1000);
  servo2.write(hold);
  delay(300);
  digitalWrite(relay2, LOW);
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
    if (command == "openAll") {
      if ((Rstate1 == "Closed-OFF") && (Rstate2 == "Closed-OFF")) {
        Ropen();
      }
      command = "";
    } 
    else if (command == "closeAll") {
      if ((Rstate1 == "Opened-ON") && (Rstate2 == "Opened-ON")){
        Rclose();
      }
      command = "";
    } 

    // Changes blinds #1 ONLY to open or close
    else if (command == "open1") {
      if (Rstate1 == "Closed-OFF") {
       Ropen1();
      }
      command = "";
    } 
    else if (command == "close1") {
      if (Rstate1 == "Opened-ON") {
        Rclose1();
      }
      command = "";
    }     

    // Changes blinds #1 ONLY to open or close
    else if (command == "open2") {
      if (Rstate2 == "Closed-OFF") {
       Ropen2();
      }
      command = "";
    } 
    else if (command == "close2") {
      if (Rstate2 == "Opened-ON") {
        Rclose2();
      }
      command = "";
    }

    else if (command == "nudge1open") {
      RNudgeOpen1();
      command = "";
    } 
    else if (command == "nudge1close") {
      RNudgeClose1();
      command = "";
    } 

    else if (command == "nudge2open") {
      RNudgeOpen2();
      command = "";
    } 
    else if (command == "nudge2close") {
      RNudgeClose2();
      command = "";
    } 
    else if (command == "sync1") {
      if (Rstate1 == "Closed-OFF"){
        Rstate1 = "Opened-ON";
        command = "";
        Serial.println(Rstate1);
      }
      else if (Rstate1 == "Opened-ON"){
        Rstate1 = "Closed-OFF";
        command = "";
        Serial.println(Rstate1);
      }
    }
    else if (command == "sync2") {
      if (Rstate2 == "Closed-OFF") {
        Rstate2 = "Opened-ON";
        command = "";
        Serial.println(Rstate2);
      }
      else if (Rstate2 == "Opened-ON"){
        Rstate2 = "Closed-OFF";
        command = "";
        Serial.println(Rstate2);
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
            if (header.indexOf("GET /1st2nd/open") >= 0) { //when open pressed, open blinds
              if ((Rstate1 == "Closed-OFF") && (Rstate2 == "Closed-OFF")) {
                Ropen();
              }
            } 
            else if (header.indexOf("GET /1st2nd/close") >= 0) { //when closed pressed, close blinds
              if ((Rstate1 == "Opened-ON") && (Rstate2 == "Opened-ON")){
                Rclose();
              }
            }


            // Changes blinds #1 ONLY to open or close
            if (header.indexOf("GET /1st/open") >= 0) { //when open pressed, open blinds
              if (Rstate1 == "Closed-OFF") {
                Ropen1();
              }
            } 
            else if (header.indexOf("GET /1st/close") >= 0) { //when closed pressed, close blinds
              if (Rstate1 == "Opened-ON") {
                Rclose1();
              }
            }

            // Changes blinds #2 ONLY to open or close
            if (header.indexOf("GET /2nd/open") >= 0) { //when open pressed, open blinds
              if (Rstate2 == "Closed-OFF") {
                Ropen2();
              }
            } 
            else if (header.indexOf("GET /2nd/close") >= 0) { //when closed pressed, close blinds
              if (Rstate2 == "Opened-ON") {
                Rclose2();
              }
            }


            // NUDGE blinds #1 ONLY to open or close
            if (header.indexOf("GET /1st/nudge/open") >= 0) { //when open pressed, open blinds nudge
                RNudgeOpen1();
            } 
            else if (header.indexOf("GET /1st/nudge/close") >= 0) { //when closed pressed, close blinds nudge
                RNudgeClose1();
            }

            // NUDGE blinds #2 ONLY to open or close
            if (header.indexOf("GET /2nd/nudge/open") >= 0) { //when open pressed, open blinds nudge
                RNudgeOpen2();
            } 
            else if (header.indexOf("GET /2nd/nudge/close") >= 0) { //when closed pressed, close blinds nudge
                RNudgeClose2();
            }


            
            else if (header.indexOf("GET /sync1") >= 0){
              if (Rstate1 == "Closed-OFF"){
                Rstate1 = "Opened-ON";
              }
              else if (Rstate1 == "Opened-ON"){
                Rstate1 = "Closed-OFF";
              }
            }

            else if (header.indexOf("GET /sync2") >= 0) {
              if (Rstate2 == "Closed-OFF") {
                Rstate2 = "Opened-ON";
              }
              else if (Rstate2 == "Opened-ON"){
                Rstate2 = "Closed-OFF";
              }
            }
            
            else {
              servo1.write(hold);
              servo2.write(hold);
            }
            
            // Display the HTML web page
            client.println("<!DOCTYPE html><html>");
            client.println("<head><meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">");
            client.println("<link rel=\"icon\" href=\"data:,\">");
            // CSS to style the on/off buttons
            client.println("<style>html { font-family: Helvetica; display: inline-block; margin: 0px auto; text-align: center; background-color: red;}");
            client.println(".openClose {background-color: #77878A; border-radius: 12px; border: none; color: white; text-decoration: none; width: 175px; height: 80px; font-size: 20px; box-shadow: 0 9px #999;}");
            client.println(".openClose:active {background-color: #77878A; box-shadow: 0 5px #666; transform: translateY(4px);}");
            client.println(".darker {background-color: #3d4446;}</style></head>");
            client.println("<body><h1>Red Blinds</h1>");

            // Display current version
            client.println("<p>Version: " + version + "</p>");
               
            // Display current state, and ON/OFF buttons  
            client.println("<p>Red 1st - Currenty " + Rstate1 + "</p>");    
            client.println("<p>Red 2nd - Currenty " + Rstate2 + "</p>");    
                                    
            // Display OPEN/CLOSE buttons
            client.println("<p><a href=\"/1st2nd/open\"><button class='openClose'>OPEN Red 1+2</button></a><a href=\"/1st2nd/close\"><button class='openClose'>CLOSE Red 1+2</button></a></p>");
            client.println("<p><a href=\"/1st/open\"><button class='openClose'>OPEN Red 1</button></a><a href=\"/1st/close\"><button class='openClose'>CLOSE Red 1</button></a></p>");
            client.println("<p><a href=\"/2nd/open\"><button class='openClose'>OPEN Red 2</button></a><a href=\"/2nd/close\"><button class='openClose'>CLOSE Red 2</button></a></p>");

            client.println("<p><a href=\"/1st/nudge/open\"><button class='openClose'>Nudge OPEN  Red 1</button></a><a href=\"/1st/nudge/close\"><button class='openClose'>Nudge CLOSE Red 1</button></a></p>");
            client.println("<p><a href=\"/2nd/nudge/open\"><button class='openClose'>Nudge OPEN  Red 2</button></a><a href=\"/2nd/nudge/close\"><button class='openClose'>Nudge CLOSE Red 2</button></a></p>");
            
            client.println("<p><a href=\"/sync1\"><button class='openClose'>Sync 1</button></a><a href=\"/sync2\"><button class='openClose'>Sync 2</button></a></p>");
            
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
