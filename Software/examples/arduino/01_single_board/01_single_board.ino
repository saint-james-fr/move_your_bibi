// Move Your Bibi - single board (9 pots, 1 ADC pin)
//
// Wiring (Daisy Pod defaults ? change pins for your MCU):
//   S0?S3 ? board address bus
//   ADC1 ? board ADC1 / J1 pin 8
//
// Mapping: values[rv] follows RV1..RV9 (see README). RV1 = K8 top-left.

#include "../../../include/arduino/move_your_bibi.h"

constexpr MuxPins SELECT_PINS = {15, 16, 17, 18}; // Daisy Pod D15?D18 (S0?S3)
constexpr uint8_t ADC_PIN = A0;                   // Daisy Pod A0 (ADC1)

MoveYourBibi bibi(SELECT_PINS, ADC_PIN);

void setup() {
  Serial.begin(115200);
  while (!Serial) {
  }

  bibi.begin();
  Serial.println("Move Your Bibi ? 1 board, 9 pots");
  Serial.println("RV1=K8 top-left ? RV9=K9 bottom-right");
}

void loop() {
  uint16_t byRv[POTS_PER_BOARD];
  bibi.readAllByRv(byRv);

  // Print using silkscreen K labels (RV_TO_KEY maps RV index ? K net)
  Serial.print("K");
  Serial.print(RV_TO_KEY[0]);
  Serial.print("=");
  Serial.print(byRv[0]);
  Serial.print(" K");
  Serial.print(RV_TO_KEY[1]);
  Serial.print("=");
  Serial.print(byRv[1]);
  Serial.print(" K");
  Serial.print(RV_TO_KEY[2]);
  Serial.println("=");
  Serial.println(byRv[2]);

  Serial.print("K");
  Serial.print(RV_TO_KEY[3]);
  Serial.print("=");
  Serial.print(byRv[3]);
  Serial.print(" K");
  Serial.print(RV_TO_KEY[4]);
  Serial.print("=");
  Serial.print(byRv[4]);
  Serial.print(" K");
  Serial.print(RV_TO_KEY[5]);
  Serial.println("=");
  Serial.println(byRv[5]);

  Serial.print("K");
  Serial.print(RV_TO_KEY[6]);
  Serial.print("=");
  Serial.print(byRv[6]);
  Serial.print(" K");
  Serial.print(RV_TO_KEY[7]);
  Serial.print("=");
  Serial.print(byRv[7]);
  Serial.print(" K");
  Serial.print(RV_TO_KEY[8]);
  Serial.println("=");
  Serial.println(byRv[8]);
  Serial.println("---");

  delay(100);
}
