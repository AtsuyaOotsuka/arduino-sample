#include <SPI.h>
#include <MFRC522.h>
#include <Stepper.h> 

#include <WiFiS3.h>

#include "arduino_secrets.h" 

#define RST_PIN 9  // Reset pin
#define SS_PIN 10  // Slave select pin

#define STEPS 2038                   // Define the number of steps per revolution for the motor
Stepper stepper(STEPS, 2, 3, 4, 5);  // Initialize stepper object and set pin connections (IN1, IN2, IN3, IN4)

char ssid[] = SECRET_SSID;        // your network SSID (name)
char pass[] = SECRET_PASS;    // your network password (use for WPA, or use as key for WEP)
int status = WL_IDLE_STATUS;     // the WiFi radio's status
const IPAddress ip(10,0,255,101);
const IPAddress subnet(255,255,0,0);
const IPAddress gateway(10,0,0,1);
const IPAddress dns_server(10,0,0,1);

WiFiClient client;

IPAddress server(10,0,0,129);

String response = "";
String OK = "OK";

MFRC522 rfid(SS_PIN, RST_PIN); // Create an instance of the MFRC522 library

void setup() {
  Serial.begin(9600);
  while (!Serial);

  SPI.begin();      // Initialize SPI bus
  rfid.PCD_Init();  // Initialize RFID reader

  if (WiFi.status() == WL_NO_MODULE) {
    Serial.println("Communication with WiFi module failed!");
    // don't continue
    while (true);
  }

  // WiFi.config(ip,dns_server,gateway,subnet);

  String fv = WiFi.firmwareVersion();
  if (fv < WIFI_FIRMWARE_LATEST_VERSION) {
    Serial.println("Please upgrade the firmware");
  }

  // attempt to connect to WiFi network:
  while (status != WL_CONNECTED) {
    Serial.print("Attempting to connect to WPA SSID: ");
    Serial.println(ssid);
    // Connect to WPA/WPA2 network:
    status = WiFi.begin(ssid, pass);

    // wait 10 seconds for connection:
    delay(10000);
  }

  Serial.println("RC522 RFID Reader Initialized");
  printCurrentNet();
  printWifiData();
}

  bool isOpen = false;


void loop() {
  // Check for a new card
  if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial()) {
    return;
  }

	char uid[32] = {0};
	char *p = uid;

	for (byte i = 0; i < rfid.uid.size; i++) {
			sprintf(p, "%02X", rfid.uid.uidByte[i]);
			p += 2;
	}

	Serial.println(uid);

  if (check(uid)) {
      if (isOpen) {
            Serial.println("CLOSE");
          close();
          isOpen = false;
      } else {
            Serial.println("OPEN");
          open();
          isOpen = true;
      }
  }

  rfid.PICC_HaltA(); // Halt the card
}

void open() {
  stepper.setSpeed(15);
  stepper.step(STEPS);  // Rotate one full revolution clockwise
}

void close() {
  stepper.setSpeed(15);
  stepper.step(-STEPS);  // Rotate one full revolution clockwise
}

bool check(char* uid) {
  if (client.connect(server, 8080)) {
    Serial.println("[connected]");

    // Make a HTTP request
    client.print("GET /?uid=");
    client.print(uid);
    client.println(" HTTP/1.1");
    client.println("Host: 10.0.0.129");
    client.println("Connection: close");
    client.println();

    // Wait for the response and save it into a String variable
    int i = 0;
    bool body = false;

    response = "";
    while(client.connected() || client.available()){
      if(client.available()){
        String line = client.readStringUntil('\n');
        if(body){
          response += line;
        }
        if(line == "\r"){
          body = true;
        }
      }
    }
    client.stop();
    Serial.println("Response:");
    Serial.println(response);
    response.trim();
    Serial.print("response=[");
    Serial.print(response);
    Serial.println("]");
    if (response == "OK") {
        return true;
    }
      return false;
  } else {
    Serial.println("[connection failed!]");
    client.stop();
    return false;
  }
}

void printCurrentNet() {
  // print the SSID of the network you're attached to:
  Serial.print("SSID: ");
  Serial.println(WiFi.SSID());

  // print the MAC address of the router you're attached to:
  byte bssid[6];
  WiFi.BSSID(bssid);
  Serial.print("BSSID: ");
  printMacAddress(bssid);

  // print the received signal strength:
  long rssi = WiFi.RSSI();
  Serial.print("signal strength (RSSI):");
  Serial.println(rssi);

  // print the encryption type:
  byte encryption = WiFi.encryptionType();
  Serial.print("Encryption Type:");
  Serial.println(encryption, HEX);
  Serial.println();
}

void printMacAddress(byte mac[]) {
  for (int i = 5; i >= 0; i--) {
    if (mac[i] < 16) {
      Serial.print("0");
    }
    Serial.print(mac[i], HEX);
    if (i > 0) {
      Serial.print(":");
    }
  }
  Serial.println();
}

void printWifiData() {
  // print your board's IP address:
  IPAddress ip = WiFi.localIP();
  Serial.print("IP Address: ");
  
  Serial.println(ip);

  // print your MAC address:
  byte mac[6];
  WiFi.macAddress(mac);
  Serial.print("MAC address: ");
  printMacAddress(mac);
}