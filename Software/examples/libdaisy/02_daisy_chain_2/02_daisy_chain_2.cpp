/**
 * Move Your Bibi - libDaisy / Daisy Pod example (2 boards, 18 pots)
 *
 * Build (from this directory):
 *   git clone https://github.com/electro-smith/libDaisy Software/libDaisy   # once
 *   make
 *   make program-dfu
 *
 * Shared bus (straight-through Dupont ribbon between boards):
 *   3V3A, GND, S0, S1, S2, S3
 *
 * Cross-cable hack:
 *   Board 2 ADC1 -> Board 1 ADC2 (J1 pin 7)
 *   Board 1 ADC1 -> Seed A1 (D16)
 *   Board 1 ADC2 -> Seed A2 (D17)  (carries Board 2 signal)
 *
 * Default mux pins (PodPins::Default): S0-S3 = D7-D10 on J1.
 */

#include "daisy_pod.h"
#include "move_your_bibi.h"

using namespace daisy;
using namespace move_your_bibi;

DaisyPod hw;
Chain    chain;

static constexpr Pin     kAdcPins[] = {seed::A1, seed::A2};
static constexpr uint8_t kBoardCount = 2;

int main(void)
{
    hw.Init();
    hw.seed.StartLog(false);

    chain.Init(hw.seed, PodPins::Default(), kAdcPins, kBoardCount);

    hw.seed.PrintLine("Move Your Bibi - libDaisy 2-board chain");
    hw.seed.PrintLine("Board1 ADC1=A1, Board2 via cross-cable on A2");

    while(1)
    {
        for(uint8_t board = 0; board < kBoardCount; ++board)
        {
            float values[POTS_PER_BOARD];
            chain.ReadBoardByRvFloat(board, values);

            hw.seed.Print("Board %d: ", board + 1);
            for(uint8_t rv = 0; rv < POTS_PER_BOARD; ++rv)
            {
                hw.seed.Print("K%d=%.3f ", RV_TO_KEY[rv], values[rv]);
            }
            hw.seed.PrintLine("");
        }

        hw.seed.PrintLine("---");
        System::Delay(250);
    }
}
