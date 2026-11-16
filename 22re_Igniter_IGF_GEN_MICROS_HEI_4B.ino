/*

      HEI to 22re code
      
The ecu for the 22re and Chevy's Hei igniter have send and recieve very similar signals. This code
determines what signal is reliable, IGT or NE, and sends 5v to the advance pin on the Hei. That will
switch it from using the signal it generates to make spark to the ecu signal. This code also generates
an IGF signal for the Toyota ecu to fire the injectors.

Created in 2026
Paul Dueck

*/
#include "MultiMap.h"
#include "PinChangeInterrupt.h"
const int IGF = 1;      // IGF output pin
const int NE = 3;       // NE input pin
const int IGT = 4;      // IGT input pin
const int HEITIME = 0;  // HEI timing ignore pin?

volatile bool IGF_trigger;        // Triggers IGF pulse
volatile byte IGT_hap;            // IGT State
volatile unsigned long IGT_last;  // Last time IGT was validated
const int IGT_amount = 3;         // Amount of times IGT needs to trigger
const int IGT_drop = 300;         // Time before switch to NE
const int IGT_start = IGT_amount * IGT_drop;        // Time before IGT_hap is reset back to 0 in case of not being used
const int IGF_time = 1200;        // Duration of the IGF
unsigned long IFG_micros;         // To keep time


void setup() {
  pinMode(IGF, OUTPUT);
  pinMode(HEITIME, OUTPUT);
  pinMode(NE, INPUT_PULLUP);
  pinMode(IGT, INPUT_PULLUP);
  attachPCINT(digitalPinToPCINT(IGT), IGT_sense, FALLING);
  attachPCINT(digitalPinToPCINT(NE), NE_sense, FALLING);
  delay(20);  // Let the Arduino settle before work
}

void loop() {
  // IGF generation
  if (IGF_trigger == 1) {  //If the ISRs have been triggered, set output to high and reset the LOW timer
    digitalWrite(IGF, LOW);
    IFG_micros = micros();
    IGF_trigger = 0;
  }
  if (micros() - IFG_micros >= IGF_time) {  //If LOW timer has been reset, wait for set time then go LOW
    digitalWrite(IGF, HIGH);
  }

  // Hei IGT input switching
  if (millis() >= IGT_last) {
    IGT_last = millis() + IGT_start;
    digitalWrite(HEITIME, LOW);
    IGT_hap = 0;
  }
}

void IGT_sense() {  //IGT isr
  IGT_hap = IGT_hap + 1;
  if (IGT_hap >= IGT_amount) {
    IGT_last = millis() + IGT_drop;
    digitalWrite(HEITIME, HIGH);
  }
  if (IGT_hap >= IGT_amount + 100) {
    IGT_hap = IGT_amount + 100;
    ;
  }
  if (IGT_hap >= IGT_amount) {
    IGF_trigger = 1;
  }
}

void NE_sense() {  //NE isr
  if (IGT_hap >= IGT_amount) {
    return;
  } else {
    IGF_trigger = 1;
  }
}
