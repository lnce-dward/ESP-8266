#include <Arduino.h>
#include <IRremoteESP8266.h>
#include <IRrecv.h>
#include <IRutils.h>

const uint16_t receiverPin = 14;
const uint16_t ledPin = 12;

IRrecv irrecv(kreceiverPin);
decode_results results;

void setup(){
  Serial.begin(115200);
  pinMode(ledPin, OUTPUT);
  pinMode(LED_BUILTIN,OUTPUT);

  irrecv.enableIRIn();
  Serial.println("IR Receiver Ready. Press any remote button...");
}

void loop() {
  if (irrec.decode(&results)){
    Serial.print("Raw (hex): 0x");
    Serial.printlm(results..value, HEX);

    if (results.value == 0xFF02FD) {
      digitalWrite(ledPin, HIGH);
      Serial.println("LED ON");
    }

    else if (results.value == 0xFFA857){
      digitalWrite(ledPin, LOW);
      Serial.println("LED OFF");
    }

    irrecv.resume(); //Receive next value
  }
}
