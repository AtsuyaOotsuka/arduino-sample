#include <IRremote.h>

int receiverPin = 9;
int ledPin = 13;

void setup() {
  Serial.begin(9600);
  IrReceiver.begin(receiverPin, true); 
  pinMode( ledPin, OUTPUT );
}

void loop() {
  if (IrReceiver.decode()) {

    IrReceiver.printIRResultShort(&Serial);

    if (IrReceiver.decodedIRData.decodedRawData == 0x00000000) {
      digitalWrite(ledPin, HIGH);
      delay(1000);
      digitalWrite(ledPin, LOW);
    }

    IrReceiver.resume();
  }
}