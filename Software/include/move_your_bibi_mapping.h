#pragma once

#include <cstdint>

// Pin-swapped mux routing (see README mapping table).
// Index 0 = RV1 (top-left, K8) … index 8 = RV9 (bottom-right, K9).
constexpr uint8_t MUX_CHANNELS[9] = {7, 6, 5, 4, 3, 2, 1, 0, 8};

// Mux channel (0–8) ? silkscreen net K1..K9
constexpr uint8_t MUX_CHANNEL_TO_KEY[9] = {1, 2, 3, 4, 5, 6, 7, 8, 9};

// RV index (0 = RV1 … 8 = RV9) ? silkscreen net K1..K9
constexpr uint8_t RV_TO_KEY[9] = {8, 7, 6, 5, 4, 3, 2, 1, 9};

constexpr uint8_t POTS_PER_BOARD = 9;
constexpr uint8_t MUX_CHANNELS_USED = 9;
constexpr uint8_t MUX_SETTLE_US = 50;
