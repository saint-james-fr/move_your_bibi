---
name: move-your-bibi
description: >-
  Integrate Move Your Bibi (9-pot CD74HC4067 shield) into user firmware — Arduino,
  libDaisy/Daisy Pod, or other 3.3 V MCUs. Use when wiring pots, reading mux channels,
  daisy-chaining boards, or porting examples from this repo into another project.
---

# Move Your Bibi — firmware integration

Read [AGENTS.md](../../AGENTS.md) first. It contains the copy-paste prompt, mapping tables, wiring checklists, and minimal code templates.

## Non-negotiable rules

1. **Always** include `move_your_bibi_mapping.h` — pots are pin-swapped on the PCB.
2. **Never** map silkscreen `K1`–`K9` directly to mux channels.
3. **Never** use libDaisy `AdcChannelConfig::InitMux()` for this board (CD405x, not CD4067).
4. Wait **`MUX_SETTLE_US` (50 µs)** after changing S0–S3 before ADC read.
5. Logic and ADC reference: **3.3 V only**.

## Mapping (memorize or copy from header)

```cpp
constexpr uint8_t MUX_CHANNELS[9] = {7, 6, 5, 4, 3, 2, 1, 0, 8}; // RV index ? mux ch
constexpr uint8_t RV_TO_KEY[9]     = {8, 7, 6, 5, 4, 3, 2, 1, 9}; // RV index ? K net
```

- `readRv(0)` / `ReadRv(0)` ? RV1, silkscreen **K8**, mux channel **7**
- `readKey(8)` ? same pot

## Which driver

| Platform | Header | Class |
| :------- | :----- | :---- |
| Arduino | `arduino/move_your_bibi.h` | `MoveYourBibi`, `MoveYourBibiChain` |
| libDaisy / Daisy Pod | `libdaisy/move_your_bibi.h` | `move_your_bibi::Board`, `move_your_bibi::Chain` |
| Other | Copy mapping only; implement GPIO + ADC per AGENTS.md | — |

Default Daisy Pod pins (`PodPins::Default()`): S0–S3 = D7–D10, ADC1 = A1.

## Daisy chain

- **2 boards:** shared bus + Board2 ADC1 ? Board1 ADC2; MCU reads 2 ADC pins on Board1 path.
- **3+ boards:** shared bus + each board ADC1 ? separate MCU ADC (up to 5 on libDaisy `Chain::kMaxBoards`).

| Platform | Example |
| :------- | :------ |
| Arduino | `Software/examples/arduino/02_daisy_chain_2`, `03_daisy_chain_3_plus` |
| libDaisy | `Software/examples/libdaisy/02_daisy_chain_2` |

**ADC sharing:** When the host already uses ADC (e.g. Pod pots), use `Chain::InitMux` + `BeginAdcPoll`/`EndAdcPoll` — stop host ADC before polling, restore after. See AGENTS.md — libDaisy.

## Workflow for “add to my project”

1. Copy headers from `Software/include/` into the user’s tree.
2. Wire pins; set `MuxPins` / `PodPins` to match their MCU.
3. Start from closest example in `Software/examples/`.
4. Use `readAllByRv` / `ReadAllByRvFloat` for arrays; use `RV_TO_KEY` for UI labels matching silkscreen.

## Repo maintenance (only when editing move_your_bibi itself)

- Keep README mapping table ? `move_your_bibi_mapping.h` in sync.
- New examples under `Software/examples/{arduino,libdaisy}/`.
