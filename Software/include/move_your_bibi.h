#pragma once

#include <Arduino.h>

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

struct MuxPins {
  uint8_t s0;
  uint8_t s1;
  uint8_t s2;
  uint8_t s3;
};

class MoveYourBibi {
 public:
  MoveYourBibi(MuxPins selectPins, uint8_t adcPin)
      : selectPins_(selectPins), adcPin_(adcPin) {}

  void begin() {
    pinMode(selectPins_.s0, OUTPUT);
    pinMode(selectPins_.s1, OUTPUT);
    pinMode(selectPins_.s2, OUTPUT);
    pinMode(selectPins_.s3, OUTPUT);
    pinMode(adcPin_, INPUT);
  }

  void selectChannel(uint8_t channel) {
    digitalWrite(selectPins_.s0, channel & 0x01);
    digitalWrite(selectPins_.s1, (channel >> 1) & 0x01);
    digitalWrite(selectPins_.s2, (channel >> 2) & 0x01);
    digitalWrite(selectPins_.s3, (channel >> 3) & 0x01);
    delayMicroseconds(MUX_SETTLE_US);
  }

  uint16_t readRawChannel(uint8_t channel) {
    selectChannel(channel);
    return analogRead(adcPin_);
  }

  // rvIndex: 0 = RV1 … 8 = RV9
  uint16_t readRv(uint8_t rvIndex) {
    return readRawChannel(MUX_CHANNELS[rvIndex]);
  }

  // keyNumber: silkscreen net K1..K9
  uint16_t readKey(uint8_t keyNumber) {
    for (uint8_t channel = 0; channel < MUX_CHANNELS_USED; ++channel) {
      if (MUX_CHANNEL_TO_KEY[channel] == keyNumber) {
        return readRawChannel(channel);
      }
    }
    return 0;
  }

  // values[channel] indexed by mux channel 0..8 (K1 at [0], K8 at [7], …)
  void readAllByMuxChannel(uint16_t* values) {
    for (uint8_t channel = 0; channel < MUX_CHANNELS_USED; ++channel) {
      values[channel] = readRawChannel(channel);
    }
  }

  // values[rvIndex] indexed by RV1..RV9 (same order as silkscreen layout)
  void readAllByRv(uint16_t* values) {
    for (uint8_t rv = 0; rv < POTS_PER_BOARD; ++rv) {
      values[rv] = readRv(rv);
    }
  }

 private:
  MuxPins selectPins_;
  uint8_t adcPin_;
};

class MoveYourBibiChain {
 public:
  MoveYourBibiChain(MuxPins selectPins, const uint8_t* adcPins, uint8_t boardCount)
      : selectPins_(selectPins), adcPins_(adcPins), boardCount_(boardCount) {}

  void begin() {
    pinMode(selectPins_.s0, OUTPUT);
    pinMode(selectPins_.s1, OUTPUT);
    pinMode(selectPins_.s2, OUTPUT);
    pinMode(selectPins_.s3, OUTPUT);

    for (uint8_t board = 0; board < boardCount_; ++board) {
      pinMode(adcPins_[board], INPUT);
    }
  }

  void selectChannel(uint8_t channel) {
    digitalWrite(selectPins_.s0, channel & 0x01);
    digitalWrite(selectPins_.s1, (channel >> 1) & 0x01);
    digitalWrite(selectPins_.s2, (channel >> 2) & 0x01);
    digitalWrite(selectPins_.s3, (channel >> 3) & 0x01);
    delayMicroseconds(MUX_SETTLE_US);
  }

  uint16_t readRaw(uint8_t boardIndex, uint8_t channel) {
    selectChannel(channel);
    return analogRead(adcPins_[boardIndex]);
  }

  uint16_t readRv(uint8_t boardIndex, uint8_t rvIndex) {
    return readRaw(boardIndex, MUX_CHANNELS[rvIndex]);
  }

  uint16_t readKey(uint8_t boardIndex, uint8_t keyNumber) {
    for (uint8_t channel = 0; channel < MUX_CHANNELS_USED; ++channel) {
      if (MUX_CHANNEL_TO_KEY[channel] == keyNumber) {
        return readRaw(boardIndex, channel);
      }
    }
    return 0;
  }

  // values[board * 9 + rvIndex], RV1..RV9 per board (silkscreen layout order)
  void readAllByRv(uint16_t* values) {
    for (uint8_t board = 0; board < boardCount_; ++board) {
      for (uint8_t rv = 0; rv < POTS_PER_BOARD; ++rv) {
        const uint8_t index = board * POTS_PER_BOARD + rv;
        values[index] = readRv(board, rv);
      }
    }
  }

  uint8_t totalPots() const { return boardCount_ * POTS_PER_BOARD; }

 private:
  MuxPins selectPins_;
  const uint8_t* adcPins_;
  uint8_t boardCount_;
};
