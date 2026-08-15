// Move Your Bibi - 2 boards daisy-chained (18 pots, 2 ADC pins)
//
// Shared bus (straight-through Dupont ribbon between boards):
//   3V3A, GND, S0, S1, S2, S3
//
// Cross-cable hack:
//   Board 2 ADC1 → Board 1 ADC2 (J1 pin 7)
//   Board 1 ADC1 → MCU analog pin A0
//   Board 1 ADC2 → MCU analog pin A1  (carries Board 2 signal)

#include "../../../include/arduino/move_your_bibi.h"

constexpr MuxPins SELECT_PINS = {15, 16, 17, 18};
constexpr uint8_t ADC_PINS[] = {A0, A1}; // Board 1, Board 2
constexpr uint8_t BOARD_COUNT = 2;

MoveYourBibiChain chain(SELECT_PINS, ADC_PINS, BOARD_COUNT);

void setup() {
  Serial.begin(115200);
  while (!Serial) {
  }

  chain.begin();
  Serial.println("Move Your Bibi — 2 boards, 18 pots");
}

void loop() {
  uint16_t values[BOARD_COUNT * POTS_PER_BOARD];
  chain.readAllByRv(values);

  for (uint8_t board = 0; board < BOARD_COUNT; ++board) {
    Serial.print("Board ");
    Serial.print(board + 1);
    Serial.print(": ");

    const uint8_t base = board * POTS_PER_BOARD;
    for (uint8_t rv = 0; rv < POTS_PER_BOARD; ++rv) {
      Serial.print("K");
      Serial.print(RV_TO_KEY[rv]);
      Serial.print("=");
      Serial.print(values[base + rv]);
      if (rv < POTS_PER_BOARD - 1) {
        Serial.print(" ");
      }
    }
    Serial.println();
  }

  Serial.println("---");
  delay(100);
}
