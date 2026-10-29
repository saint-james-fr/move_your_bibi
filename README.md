# 🧙‍♂️ Move Your Bibi - Analog Pot Expansion Board

![Move Your Bibi](Assets/hero.png)

![Move Your Bibi on Daisy Pod](Assets/pic1.jpeg)

![Move Your Bibi PCB and enclosure](Assets/pic2.jpeg)

## 🌟 About the Project

"Move Your Bibi" is an expansion board (shield/breakout) designed to add **9 analog inputs (potentiometers)** using a single **ADC pin** plus **4 digital address lines** (`S0`–`S3`).

The project started as a **Daisy Seed / Daisy Pod** expansion: the `J1`/`J2` headers follow the Pod pinout for a plug-and-play Dupont connection. In practice, the board is **MCU-agnostic** — any **3.3 V microcontroller** with at least **1 ADC input** and **4 GPIO outputs** can drive the `CD74HC4067` multiplexer (Arduino, Teensy, RP2040, STM32, ESP32, etc.). You only need to wire power, ground, the address bus, and one analog read pin.

To save microcontroller pins, the board uses a **CD74HC4067** analog multiplexer (16 channels). Routing has been optimized for clean signal reading thanks to a dedicated decoupling capacitor and a dual ground plane (Top/Bottom).

## 🤝 Similar Projects & What Makes This Different

Plenty of excellent open projects already use the **CD74HC4067** to multiply analog inputs — and they are worth studying:

- **[RobTillaart/HC4067](https://github.com/RobTillaart/HC4067)** — mature Arduino library for the 4067 chip itself.
- **[sparkfun/Analog_Digital_MUX_Breakout](https://github.com/sparkfun/Analog_Digital_MUX_Breakout)** — bare breakout board (chip only, no pots).
- **[ghostintranslation/motherboard9](https://github.com/ghostintranslation/motherboard9)** — 9-control Eurorack platform (Teensy 4 + mux matrix for pots, encoders, buttons).
- **[kinoshita-lab/8-knobs-san](https://github.com/kinoshita-lab/8-knobs-san)** — compact 8-pot PCB with mux; supports chaining boards via `/Enable`.
- **[Testbild-synth/super-sweet-16](https://github.com/Testbild-synth/super-sweet-16)** — 16-pot Eurorack module with a 4067 on a single PCB.
- **[electro-smith/DaisyExamples](https://github.com/electro-smith/DaisyExamples/tree/master/pod)** — official Daisy Pod firmware examples (2 onboard pots; no 9-pot expansion shield).
- **[tttapa/Control-Surface](https://github.com/tttapa/Control-Surface)** — full MIDI controller framework with multiplexer support.

**Move Your Bibi** sits in a different niche. Those projects typically give you a **library**, a **bare mux breakout**, or a **platform tied to one ecosystem** (Teensy Eurorack, Arduino Nano, etc.). This repo ships a **complete, fabricatable shield**: 9 hand-soldered Alpha tall trimmers, SMT-assembled mux, Gerbers, schematic PDFs, and a **documented pin-swapping lookup table** (`RV1`–`RV9` → mux channel) so firmware reads the correct pot without guesswork. It is **Daisy Pod pinout-native** (`J1`/`J2`) yet **MCU-agnostic** at 3.3 V, and it documents a **daisy-chain wiring strategy** (shared `S0`–`S3` bus, cross-cable `ADC1`→`ADC2` hack, flying jumpers for 3+ boards) that most generic 4067 tutorials do not cover. If you only need the chip on a breadboard, SparkFun + RobTillaart are the right starting point; if you want a **ready-to-mount 9-knob expansion** with open hardware files and copy-paste firmware, that is what this project is for.

## 🔗 Daisy-Chaining Capabilities (Expand Your Setup!)

While a single "Move Your Bibi" board gives you 9 potentiometers, the real magic lies in its ability to be daisy-chained. You can link multiple boards together to build a massive controller using the exact same 4 digital address pins (S0-S3) and just one extra ADC pin per board!

Because Power (`3V3A`, `GND`) and Address lines (`S0` to `S3`) are routed straight through the `J1` and `J2` headers, they act as a shared bus. Here is how to expand your setup:

### 🔌 Chaining 2 Boards (18 Pots) - _The "Cross-Cable" Hack_

1. Connect `3V3A`, `GND`, and `S0-S3` straight through from Board 2 to Board 1 using a standard female-to-female Dupont ribbon.
2. **The Hack:** Take the wire coming from **`ADC1` on Board 2** and cross it over to plug it into **`ADC2` on Board 1**.
3. The `ADC2` trace on Board 1 safely bypasses its own multiplexer and carries Board 2's signal straight to your host MCU. You now control 18 pots with only 2 analog pins!

### 🚀 Chaining 3 or More Boards (27+ Pots) - _The "Flying Jumper" Method_

Want to go even bigger? You are only limited by how many free ADC inputs your MCU exposes (on a Daisy Seed, up to ~10 analog pins are available on the breakout headers).

1. Daisy-chain the shared bus (Power and S0-S3) across all your boards.
2. For the 3rd board (and any subsequent boards), take a single "flying" jumper wire from its **`ADC1`** output and plug it directly into any free analog pin on your MCU (e.g. Daisy `A3`/`A4`, Arduino `A0`, Teensy `A2`, etc.).
3. **The theoretical limit:** With enough ADC channels on your host (e.g. 10 on a Daisy Seed), you could chain multiple boards to control **90 potentiometers** using only 4 digital pins and one analog pin per board!

## 🛠️ Bill of Materials (BOM)

|  Qty  | Component                    | Description                                           | Reference / Supplier                                        | Warehouse (Entrepôt) | Assembly               |
| :---: | :--------------------------- | :---------------------------------------------------- | :---------------------------------------------------------- | :------------------- | :--------------------- |
| **9** | **Alpha Tall Trimmer 9mm**   | B10K potentiometer (Linear).                          | [Thonk](https://www.thonk.co.uk/shop/alpha-tall-trimmers/)  | Thonk                | Hand soldered          |
| **9** | **Tall Trimmer Topper**      | Colored caps for potentiometers                       | [Thonk](https://www.thonk.co.uk/shop/tall-trimmer-toppers/) | Thonk                | Optional / Manual      |
| **1** | **CD74HC4067M96**            | Multiplexer IC (SOIC-24 package)                      | LCSC: `C496123`                                             | LCSC                 | Factory assembly (SMT) |
| **1** | **100nF Capacitor**          | 0603 X7R (Multiplexer VCC bypass)                     | LCSC: `C14663`                                              | LCSC                 | Factory assembly (SMT) |
| **2** | **Header 1x12 (2.54mm)**     | Male connectors. _Daisy Pod pinout on `J1`/`J2`_      | Generic                                                     | —                    | Hand soldered          |
| **4** | **M3 Standoff (entretoise)** | Nylon M3 standoffs for mounting holes `SCREW1–SCREW4` | Generic (height depends on your stack)                      | —                    | Hand assembled         |
| **4** | **M3 Screw**                 | For `SCREW1–SCREW4` mounting holes                    | Generic                                                     | —                    | Hand assembled         |

> **Assembly note:** On a Daisy Pod, the 1x12 headers connect to the empty holes via Dupont cables (Female-Female) or direct soldering. On other MCUs, wire `3V3A`, `GND`, `S0`–`S3`, and `ADC1` to matching pins on your board.

## 📁 Repository Structure

```
move_your_bibi/
├── Hardware/
│   ├── Source/     # EasyEDA Pro project (.eprj2)
│   ├── Gerbers/    # Fabrication archives (.zip)
│   └── PDF/        # Schematic, PCB layout, BOM, and board renders
├── Software/       # Firmware drivers + examples
│   ├── include/    # Drivers (arduino/, libdaisy/) + shared mapping
│   └── examples/   # All runnable examples
│       ├── arduino/
│       └── libdaisy/
├── AGENTS.md       # Integration guide + copy-paste prompt for coding agents
├── .cursor/skills/ # Cursor skill (move-your-bibi)
├── LICENSE         # CERN-OHL-W-2.0
└── README.md
```

## ⚙️ Fabrication Files (Hardware)

Design files were created in EasyEDA Pro.

- `Hardware/Source/` : EasyEDA Pro project source (`move_your_bibi_v2.eprj2`).
- `Hardware/Gerbers/` : `.zip` archives ready to send to JLCPCB or OSH Park.
- `Hardware/PDF/` : EasyEDA PDF exports (not just PCB renders):
  - `Gerber_move your bibi_PCB2.pdf` — electrical schematic
  - `Gerber_move your bibi_PCB2_Backbone.pdf` — schematic (Backbone variant)
  - `Gerber_move your bibi_PCB2_PCB_Multifiles.pdf` — full export (schematic, PCB layout, BOM, renders)
- The board was designed to use JLCPCB's **SMT Assembly** service (Top side) for surface-mount components (Multiplexer + Capacitor). Through-hole components are soldered manually.
- SMT parts use **LCSC warehouse** (`Entrepôt`) references for JLCPCB assembly (`C496123`, `C14663`).

## 🤖 Integrating into your firmware (AI / agents)

To add Move Your Bibi to **your own** sketch or synth project, use **[AGENTS.md](AGENTS.md)** — it has wiring checklists, the pin-swapping rules, minimal Arduino/libDaisy snippets, and a **copy-paste prompt** you can drop into Cursor (or any coding agent) in another repo.

Quick start for agents in this repo: [`.cursor/skills/move-your-bibi/SKILL.md`](.cursor/skills/move-your-bibi/SKILL.md).

## 💻 Software

Examples live in [`Software/examples/`](Software/examples/) (Arduino + **libDaisy**). They work on any **3.3 V** MCU with **4 GPIO outputs** and **1 ADC pin per board** in the chain.

Clone [libDaisy](https://github.com/electro-smith/libDaisy) into `Software/libDaisy` for the libDaisy builds.

> libDaisy's built-in `AdcChannelConfig::InitMux()` targets **CD405x** (3 select lines, 8 inputs). Move Your Bibi uses a **CD74HC4067** (4 lines, 9 pots) — our libDaisy driver toggles GPIO manually and reads one ADC channel.

### Pin mapping (pin swapping)

Pot traces were **pin-swapped** on the PCB so power and signal lines do not cross. The silkscreen labels (`K1`–`K9`) therefore do **not** follow mux channel order — use the lookup table below in firmware.

**Silkscreen layout** (left → right, top → bottom):

```
┌─────┬─────┬─────┐
│ K8  │ K7  │ K6  │   RV1   RV2   RV3
├─────┼─────┼─────┤
│ K5  │ K4  │ K3  │   RV4   RV5   RV6
├─────┼─────┼─────┤
│ K2  │ K1  │ K9  │   RV7   RV8   RV9
└─────┴─────┴─────┘
```

**Full correspondence table** (from schematic):

| Physical pot (BOM ref) | Position on board | Net (signal) | Mux input | Channel |
| :--------------------- | :---------------- | :----------: | :-------: | :-----: |
| **RV1**                | Top left          |     `K8`     |  **I7**   |  **7**  |
| **RV2**                | Top center        |     `K7`     |  **I6**   |  **6**  |
| **RV3**                | Top right         |     `K6`     |  **I5**   |  **5**  |
| **RV4**                | Middle left       |     `K5`     |  **I4**   |  **4**  |
| **RV5**                | Center            |     `K4`     |  **I3**   |  **3**  |
| **RV6**                | Middle right      |     `K3`     |  **I2**   |  **2**  |
| **RV7**                | Bottom left       |     `K2`     |  **I1**   |  **1**  |
| **RV8**                | Bottom center     |     `K1`     |  **I0**   |  **0**  |
| **RV9**                | Bottom right      |     `K9`     |  **I8**   |  **8**  |

Mux channels **9–15** are tied to **GND** on the board and are unused.

**In code** — index `0` = RV1, … index `8` = RV9 (see `Software/include/move_your_bibi_mapping.h`):

```cpp
// RV index (0 = RV1 … 8 = RV9) → mux channel to select (S3:S2:S1:S0)
const uint8_t MUX_CHANNELS[9] = {7, 6, 5, 4, 3, 2, 1, 0, 8};
```

- Read **RV1** (`K8`, top-left) → `MUX_CHANNELS[0]` → set address to **7**
- Read **RV9** (`K9`, bottom-right) → `MUX_CHANNELS[8]` → set address to **8**
- Read by net name `K1` → mux channel **0** (RV8)

### Examples

| Example | Path | Boards | ADC pins | Platform |
| :------ | :--- | :----: | :------- | :------- |
| Single board | [`examples/arduino/01_single_board`](Software/examples/arduino/01_single_board/) | 1 | 1 (`ADC1`) | Arduino |
| Daisy chain ×2 | [`examples/arduino/02_daisy_chain_2`](Software/examples/arduino/02_daisy_chain_2/) | 2 | 2 (`ADC1`, `ADC2`) | Arduino |
| Daisy chain ×3+ | [`examples/arduino/03_daisy_chain_3_plus`](Software/examples/arduino/03_daisy_chain_3_plus/) | 3+ | 1 per board | Arduino |
| Single board | [`examples/libdaisy/01_single_board`](Software/examples/libdaisy/01_single_board/) | 1 | 1 (`ADC1`) | libDaisy / Daisy Pod |
| Daisy chain ×2 | [`examples/libdaisy/02_daisy_chain_2`](Software/examples/libdaisy/02_daisy_chain_2/) | 2 | 2 (`A1`, `A2`) | libDaisy / Daisy Pod |

**libDaisy build:** `cd Software/examples/libdaisy/01_single_board && make && make program-dfu` — USB serial @ 115200.

For daisy-chained boards on libDaisy, use the **`Chain`** class (`Init` for a dedicated ADC, or `InitMux` + `BeginAdcPoll`/`EndAdcPoll` when sharing ADC with other onboard controls). Up to **5 boards** (`Chain::kMaxBoards`).

Default Pod pins (`PodPins::Default()`): `S0`–`S3` = `D7`–`D10`, `ADC1` = `A1` (`D16`) on Move Your Bibi `J1`.

**Arduino daisy-chain wiring recap:**
- 2 boards: cross-cable Board 2 `ADC1` → Board 1 `ADC2`
- 3+ boards: shared bus + flying jumpers from each board `ADC1` to a free MCU analog pin

All chained boards share **`3V3A`**, **`GND`**, and **`S0`–`S3`**. Only the analog return path differs per board.

## 📜 License

Hardware design files (schematics, PCB layout, Gerbers, and documentation) are licensed under **[CERN-OHL-W-2.0](LICENSE)** (CERN Open Hardware Licence v2 — Weakly Reciprocal).

You are free to use, modify, and manufacture this design. If you share modified design files, you must license those modifications under the same terms and give credit to the original author.

Future software in `Software/` will be licensed under **MIT** unless stated otherwise.

Selling assembled boards (e.g. on Etsy) is compatible with this license — you are selling a physical product and service, not restricting access to the design.
