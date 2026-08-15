# 🧙‍♂️ Move Your Bibi - Daisy Pod Expansion

![Move Your Bibi](Assets/hero.png)

## 🌟 About the Project

"Move Your Bibi" is an expansion board (shield/breakout) designed to add **9 analog inputs (potentiometers)** to the Electro-Smith Daisy Pod platform.

To save microcontroller pins, the board uses a **CD74HC4067** analog multiplexer (16 channels). Routing has been optimized for clean signal reading thanks to a dedicated decoupling capacitor and a dual ground plane (Top/Bottom).

## 🛠️ Bill of Materials (BOM)

|  Qty  | Component                  | Description                                     | Reference / Supplier                                        | Warehouse (Entrepôt) | Assembly               |
| :---: | :------------------------- | :---------------------------------------------- | :---------------------------------------------------------- | :------------------- | :--------------------- |
| **9** | **Alpha Tall Trimmer 9mm** | B10K potentiometer (Linear).                    | [Thonk](https://www.thonk.co.uk/shop/alpha-tall-trimmers/)  | Thonk                | Hand soldered          |
| **9** | **Tall Trimmer Topper**    | Colored caps for potentiometers                 | [Thonk](https://www.thonk.co.uk/shop/tall-trimmer-toppers/) | Thonk                | Optional / Manual      |
| **1** | **CD74HC4067M96**          | Multiplexer IC (SOIC-24 package)                | LCSC: `C496123`                                             | LCSC                 | Factory assembly (SMT) |
| **1** | **100nF Capacitor**        | 0603 X7R (Multiplexer VCC bypass)               | LCSC: `C14663`                                              | LCSC                 | Factory assembly (SMT) |
| **2** | **Header 1x12 (2.54mm)**   | Male connectors. _Same pinout as the Daisy Pod_ | Generic                                                     | —                    | Hand soldered          |
| **4** | **M3 Standoff (entretoise)** | Nylon M3 standoffs for mounting holes `SCREW1–SCREW4` | Generic (height depends on Daisy Pod stack)              | —                    | Hand assembled         |
| **4** | **M3 Screw**               | For `SCREW1–SCREW4` mounting holes              | Generic                                                     | —                    | Hand assembled         |

> **Assembly note:** The 1x12 headers are intended to connect to the empty holes on the Daisy Pod via Dupont cables (Female-Female) or soldered directly depending on the final integration.

## 📁 Repository Structure

```
move_your_bibi/
├── Hardware/
│   ├── Source/     # EasyEDA Pro project (.eprj2)
│   ├── Gerbers/    # Fabrication archives (.zip)
│   └── PDF/        # Schematic, PCB layout, BOM, and board renders
├── Software/       # Firmware and code examples (coming soon)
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

## 💻 Software - _Coming soon_

_(This section will contain C++/Arduino code examples for reading multiplexer values transparently.)_

### Pin mapping (Software configuration):

Physical potentiometer wiring was optimized for PCB routing (pin swapping). The logical order must be reassigned in software via a lookup table.

- mapping to be documented... \*

## 📜 License

Hardware design files (schematics, PCB layout, Gerbers, and documentation) are licensed under **[CERN-OHL-W-2.0](LICENSE)** (CERN Open Hardware Licence v2 — Weakly Reciprocal).

You are free to use, modify, and manufacture this design. If you share modified design files, you must license those modifications under the same terms and give credit to the original author.

Future software in `Software/` will be licensed under **MIT** unless stated otherwise.

Selling assembled boards (e.g. on Etsy) is compatible with this license — you are selling a physical product and service, not restricting access to the design.
