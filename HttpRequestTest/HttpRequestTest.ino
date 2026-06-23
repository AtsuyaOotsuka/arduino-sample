

#include <WiFiS3.h>

#include "arduino_secrets.h" 

#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27,16,2);

///////please enter your sensitive data in the Secret tab/arduino_secrets.h
char ssid[] = "ATYLAB";        // your network SSID (name)
char pass[] = "2580492610240";    // your network password (use for WPA, or use as key for WEP)
int status = WL_IDLE_STATUS;     // the WiFi radio's status
const IPAddress ip(10,0,255,101);
const IPAddress subnet(255,255,0,0);
const IPAddress gateway(10,0,0,1);
const IPAddress dns_server(10,0,0,1);

WiFiClient client;

IPAddress server(10,0,0,129);

String response = "";


void setup() {
  //Initialize serial and wait for port to open:
  Serial.begin(9600);

  while (!Serial) {
    ; // wait for serial port to connect. Needed for native USB port only
  }

  // check for the WiFi module:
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

  // you're connected now, so print out the data:
  Serial.print("You're connected to the network");

  lcd.init(); 
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("ATYLAB");

  printCurrentNet();
  printWifiData();


}

void loop() {
  Serial.println("----------------------");
  // check the network connection once every 10 seconds:
  delay(1000);
  con();
  lcd.clear();      // clear the LCD display
  lcd.setCursor(0, 0);
  lcd.print("ATYLAB");
  lcd.setCursor(0, 1);
  lcd.print(response);
  Serial.println("----------------------");
}

void con(){

  if (client.connect(server, 8080)) {
    Serial.println("[connected]");

    // Make a HTTP request
    client.println("GET / HTTP/1.1");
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
  } else {
    Serial.println("[connection failed!]");
    client.stop();
  }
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
