// Move Your Bibi - 3+ boards daisy-chained (27+ pots, 1 ADC pin per board)
//
// Shared bus across all boards:
//   3V3A, GND, S0, S1, S2, S3
//
// Flying jumpers (each board ADC1 → a free MCU analog pin):
//   Board 1 ADC1 → A0
//   Board 2 ADC1 → A1
//   Board 3 ADC1 → A2
//   Board N ADC1 → A(N-1)  (or any free ADC on your MCU)
//
// Increase BOARD_COUNT and add entries to ADC_PINS[] to scale further.

#include "../../../include/arduino/move_your_bibi.h"

constexpr MuxPins SELECT_PINS = {15, 16, 17, 18};

// --- Configure for your chain length ---
constexpr uint8_t BOARD_COUNT = 3;
constexpr uint8_t ADC_PINS[] = {A0, A1, A2}; // one analog pin per board

static_assert(sizeof(ADC_PINS) / sizeof(ADC_PINS[0]) == BOARD_COUNT,
              "ADC_PINS must have exactly one entry per board");

MoveYourBibiChain chain(SELECT_PINS, ADC_PINS, BOARD_COUNT);

void setup() {
  Serial.begin(115200);
  while (!Serial) {
  }

  chain.begin();
  Serial.print("Move Your Bibi — ");
  Serial.print(BOARD_COUNT);
  Serial.print(" boards, ");
  Serial.print(chain.totalPots());
  Serial.println(" pots");
}

void loop() {
  uint16_t values[BOARD_COUNT * POTS_PER_BOARD];
  chain.readAllByRv(values);

  for (uint8_t board = 0; board < BOARD_COUNT; ++board) {
    Serial.print("Board ");
    Serial.print(board + 1);
    Serial.print(" (ADC pin A");
    Serial.print(board);
    Serial.print("): ");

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
