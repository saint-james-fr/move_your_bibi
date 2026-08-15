# 🧙‍♂️ Move Your Bibi - Daisy Pod Expansion

## 🌟 About the Project

"Move Your Bibi" is an expansion board (shield/breakout) designed to add **9 analog inputs (potentiometers)** to the Electro-Smith Daisy Pod platform.

To save microcontroller pins, the board uses a **CD74HC4067** analog multiplexer (16 channels). Routing has been optimized for clean signal reading thanks to a dedicated decoupling capacitor and a dual ground plane (Top/Bottom).

## 🛠️ Bill of Materials (BOM)

|  Qty  | Component                  | Description                                     | Reference / Supplier                                        | Assembly               |
| :---: | :------------------------- | :---------------------------------------------- | :---------------------------------------------------------- | :--------------------- |
| **9** | **Alpha Tall Trimmer 9mm** | B10K potentiometer (Linear).                    | [Thonk](https://www.thonk.co.uk/shop/alpha-tall-trimmers/)  | Hand soldered          |
| **9** | **Tall Trimmer Topper**    | Colored caps for potentiometers                 | [Thonk](https://www.thonk.co.uk/shop/tall-trimmer-toppers/) | Optional / Manual      |
| **1** | **CD74HC4067M96**          | Multiplexer IC (SOIC-24 package)                | LCSC: `C496123`                                             | Factory assembly (SMT) |
| **1** | **100nF Capacitor**        | 0603 X7R (Multiplexer VCC bypass)               | LCSC: `C14663`                                              | Factory assembly (SMT) |
| **2** | **Header 1x12 (2.54mm)**   | Male connectors. _Same pinout as the Daisy Pod_ | Generic                                                     | Hand soldered          |

> **Assembly note:** The 1x12 headers are intended to connect to the empty holes on the Daisy Pod via Dupont cables (Female-Female) or soldered directly depending on the final integration.

## 📁 Repository Structure

```
move_your_bibi/
├── Hardware/
│   ├── Source/     # EasyEDA Pro project (.eprj2)
│   ├── Gerbers/    # Fabrication archives (.zip)
│   └── PDF/        # Board renders and documentation
├── Software/       # Firmware and code examples (coming soon)
├── LICENSE         # CERN-OHL-W-2.0
└── README.md
```

## ⚙️ Fabrication Files (Hardware)

Design files were created in EasyEDA Pro.

- `Hardware/Source/` : EasyEDA Pro project source (`move_your_bibi_v2.eprj2`).
- `Hardware/Gerbers/` : `.zip` archives ready to send to JLCPCB or OSH Park.
- The board was designed to use JLCPCB's **SMT Assembly** service (Top side) for surface-mount components (Multiplexer + Capacitor). Through-hole components are soldered manually.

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
