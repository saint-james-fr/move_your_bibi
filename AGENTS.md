# Agent guide — integrate Move Your Bibi into your firmware

Use this file when helping a user wire **Move Your Bibi** (9 analog pots via **CD74HC4067**) into **their** project — Arduino, libDaisy/Daisy Pod, Teensy, ESP32, etc.

Human-readable hardware docs live in [README.md](README.md). This file is optimized for coding agents.

---

## Copy-paste prompt (drop into your project chat)

```
I am using the Move Your Bibi expansion board (9 B10K pots, CD74HC4067 mux, 3.3 V only).

Hardware per board:
- 4 GPIO outputs: S0–S3 (mux address bus, shared when daisy-chained)
- 1 ADC input: ADC1 (analog return from that board’s mux)
- Power: 3V3A + GND

Critical mapping (PCB pin-swapped — do NOT assume K1 = mux channel 1):
- RV index 0..8 = physical pots RV1..RV9 (silkscreen layout order)
- MUX_CHANNELS[9] = {7, 6, 5, 4, 3, 2, 1, 0, 8}  // RV index ? mux channel
- RV_TO_KEY[9]     = {8, 7, 6, 5, 4, 3, 2, 1, 9}  // RV index ? silkscreen K net
- Read RV1 (top-left, K8) with MUX_CHANNELS[0] (= channel 7)
- Read by silkscreen label: readKey(8) or ReadKey(8) for K8

Vendor these headers from the move_your_bibi repo (copy, don’t reimplement mapping):
- Software/include/move_your_bibi_mapping.h   (always)
- Software/include/arduino/move_your_bibi.h   (Arduino)
- Software/include/libdaisy/move_your_bibi.h  (libDaisy / Daisy Pod)

After selecting a mux channel, wait MUX_SETTLE_US (50 µs) before ADC read.
Do not use libDaisy AdcChannelConfig::InitMux() — it targets CD405x (3 lines, 8 inputs), not this 4067 board.

Daisy Pod default pins (J1 Dupont): S0–S3 = D7–D10, ADC1 = A1 (D16).

Daisy-chain:
- 2 boards: shared 3V3/GND/S0–S3; cross-cable Board2 ADC1 ? Board1 ADC2; MCU reads Board1 ADC1 + ADC2
- 3+ boards: shared bus + flying jumper from each board ADC1 to a free MCU ADC pin
- Use MoveYourBibiChain (Arduino) or move_your_bibi::Chain (libDaisy, up to 5 boards)
- When sharing ADC with other controls: Chain::InitMux + BeginAdcPoll/EndAdcPoll (stop host ADC first)

Reference examples: Software/examples/arduino/ and Software/examples/libdaisy/
Full table: README.md § Pin mapping
```

---

## Quick facts

| Item | Value |
| :--- | :--- |
| MCU requirements | 3.3 V, 4× GPIO out, 1× ADC per board in chain |
| Mux IC | CD74HC4067 (16 ch; ch 9–15 tied to GND on PCB) |
| Pots per board | 9 (B10K linear) |
| Settle time | 50 µs after address change (`MUX_SETTLE_US`) |
| libDaisy built-in mux | **Wrong chip** — use manual GPIO + `InitSingle()` ADC |

---

## Files to copy into the user’s project

Minimum (any platform):

```
move_your_bibi_mapping.h    ? from Software/include/
```

Platform driver (pick one):

```
arduino/move_your_bibi.h      ? from Software/include/arduino/
libdaisy/move_your_bibi.h     ? from Software/include/libdaisy/
```

Keep `#include "../move_your_bibi_mapping.h"` paths consistent, or flatten includes and adjust.

---

## Indexing conventions (easy to get wrong)

Three ways to refer to a pot — always translate through the mapping header:

| User says | Meaning | API |
| :-------- | :------ | :-- |
| RV1 … RV9 | BOM / layout order (RV1 = top-left) | `readRv(0)` / `ReadRv(0)` |
| K1 … K9 | Silkscreen net names | `readKey(8)` for K8 |
| Mux channel 0–8 | Raw 4067 address | `readRawChannel(7)` for RV1 |

**Layout (silkscreen):**

```
K8  K7  K6   ? RV1  RV2  RV3
K5  K4  K3   ? RV4  RV5  RV6
K2  K1  K9   ? RV7  RV8  RV9
```

---

## Arduino integration (minimal)

```cpp
#include "move_your_bibi.h"

constexpr MuxPins SELECT_PINS = {s0, s1, s2, s3};  // your GPIO pins
constexpr uint8_t ADC_PIN = A0;                     // board ADC1

MoveYourBibi bibi(SELECT_PINS, ADC_PIN);

void setup() {
  bibi.begin();
}

void loop() {
  uint16_t pots[POTS_PER_BOARD];
  bibi.readAllByRv(pots);           // pots[0] = RV1, pots[8] = RV9

  uint16_t k8 = bibi.readKey(8);    // silkscreen K8 (top-left)
  uint16_t rv1 = bibi.readRv(0);
}
```

**Daisy chain (N boards):**

```cpp
constexpr uint8_t ADC_PINS[] = {A0, A1, A2};
constexpr uint8_t BOARD_COUNT = 3;
MoveYourBibiChain chain(SELECT_PINS, ADC_PINS, BOARD_COUNT);

chain.begin();
uint16_t all[BOARD_COUNT * POTS_PER_BOARD];
chain.readAllByRv(all);  // index = board * 9 + rvIndex
```

Examples: `Software/examples/arduino/01_single_board`, `02_daisy_chain_2`, `03_daisy_chain_3_plus`.

---

## libDaisy / Daisy Pod integration (minimal)

**Single board** — use `Board`:

```cpp
#include "move_your_bibi.h"

using namespace move_your_bibi;

Board bibi;

// in main, after seed.Init():
bibi.Init(seed);                    // PodPins::Default(): D7-D10, A1
// or: bibi.Init(seed, {s0, s1, s2, s3, adc1});

float values[POTS_PER_BOARD];
bibi.ReadAllByRvFloat(values);
```

**Daisy chain (2-5 boards)** — use `Chain`:

```cpp
constexpr daisy::Pin kAdcPins[] = {daisy::seed::A1, daisy::seed::A2};
Chain chain;
chain.Init(seed, PodPins::Default(), kAdcPins, 2);

float board0[POTS_PER_BOARD];
chain.ReadBoardByRvFloat(0, board0);
```

**Sharing ADC with other controls** (e.g. Daisy Pod onboard pots on D21/D15):

```cpp
Chain chain;
chain.InitMux(seed, PodPins::Default(), boardCount);

pod.StopAdc();                              // stop host ADC first
chain.BeginAdcPoll(kAdcPins, boardCount);   // temporary multi-channel ADC
chain.SelectChannel(MUX_CHANNELS[rvIndex]);
float v = chain.ReadBoardFloat(boardIndex);
chain.EndAdcPoll();
// restore host ADC (e.g. pod.StartAdc())
```

Build reference: `Software/examples/libdaisy/01_single_board/` (single), `02_daisy_chain_2/` (chain). Clone libDaisy into `Software/libDaisy` for those examples.

---

## Porting to another framework (no header yet)

Implement this sequence — do not skip settle time or remapping:

1. Configure S0–S3 as outputs; ADC pin as analog input (3.3 V reference).
2. To read RV `rvIndex` (0–8): `channel = MUX_CHANNELS[rvIndex]`.
3. Write address: `S0 = ch&1`, `S1 = (ch>>1)&1`, `S2 = (ch>>2)&1`, `S3 = (ch>>3)&1`.
4. Wait `MUX_SETTLE_US` (50 µs).
5. Sample ADC once (or average a few samples if noisy).

For daisy chain: one ADC pin per board, **one shared** S0–S3 bus; select channel once, then read each board’s ADC in turn.

---

## Wiring checklist

**Single board**

- [ ] 3V3A, GND
- [ ] S0, S1, S2, S3 ? MCU GPIO
- [ ] ADC1 ? MCU ADC

**Two boards (cross-cable)**

- [ ] Shared: 3V3A, GND, S0–S3 between boards
- [ ] Board 1 ADC1 ? MCU ADC0
- [ ] Board 2 ADC1 ? Board 1 **ADC2** (not MCU directly)
- [ ] Board 1 ADC2 ? MCU ADC1

**Three or more**

- [ ] Shared: 3V3A, GND, S0–S3
- [ ] Each board ADC1 ? distinct free MCU ADC pin

---

## Common agent mistakes

1. **Treating K number as mux channel** — K8 is RV1, mux channel 7.
2. **Using libDaisy `InitMux()`** — wrong multiplexer family.
3. **5 V logic on S0–S3** — board and pots are 3.3 V.
4. **Forgetting settle delay** — reads bleed between channels.
5. **Reordering pots in UI without `RV_TO_KEY`** — labels won’t match silkscreen.
6. **Daisy chain: reading only one ADC** — need one analog pin per board (except 2-board cross-cable path).

---

## When modifying *this* repo

- Mapping source of truth: `Software/include/move_your_bibi_mapping.h` + README table — keep in sync.
- New examples: place under `Software/examples/{arduino,libdaisy}/`, include headers via `../../../include/...`.
- libDaisy examples: `Software/libDaisy` is gitignored; document clone step in example header comment.
- Hardware edits: `Hardware/Source/move_your_bibi_v2.eprj2` (EasyEDA Pro).

---

## Related paths

| Path | Purpose |
| :--- | :--- |
| [README.md](README.md) | BOM, fabrication, full mapping table, daisy-chain photos |
| [Software/include/](Software/include/) | Drivers + mapping |
| [Software/examples/](Software/examples/) | Runnable sketches |
| [LICENSE](LICENSE) | Hardware: CERN-OHL-W-2.0; software: MIT (intended) |
