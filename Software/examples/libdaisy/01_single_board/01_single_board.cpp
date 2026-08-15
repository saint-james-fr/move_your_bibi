/**
 * Move Your Bibi - libDaisy / Daisy Pod example (1 board, 9 pots)
 *
 * Build (from this directory):
 *   git clone https://github.com/electro-smith/libDaisy Software/libDaisy   # once
 *   make
 *   make program-dfu
 *
 * Wiring: Move Your Bibi J1 -> Daisy Pod expansion headers (Dupont).
 * Default pins (PodPins::Default):
 *   S0-S3 = D7, D8, D9, D10  (J1 pins 1-4)
 *   ADC1  = A1 / D16         (J1 pin 8)
 *
 * Mapping: RV1 = K8 top-left ... RV9 = K9 bottom-right (see README).
 */

#include "daisy_pod.h"
#include "move_your_bibi.h"

using namespace daisy;
using namespace move_your_bibi;

DaisyPod hw;
Board    bibi;

int main(void)
{
    hw.Init();
    hw.seed.StartLog(false);

    bibi.Init(hw.seed);

    hw.seed.PrintLine("Move Your Bibi - libDaisy single board");
    hw.seed.PrintLine("RV1=K8 ... RV9=K9 (pin-swapped mux channels)");

    while(1)
    {
        float values[POTS_PER_BOARD];
        bibi.ReadAllByRvFloat(values);

        hw.seed.PrintLine("K%d=%.3f K%d=%.3f K%d=%.3f",
                          RV_TO_KEY[0],
                          values[0],
                          RV_TO_KEY[1],
                          values[1],
                          RV_TO_KEY[2],
                          values[2]);

        hw.seed.PrintLine("K%d=%.3f K%d=%.3f K%d=%.3f",
                          RV_TO_KEY[3],
                          values[3],
                          RV_TO_KEY[4],
                          values[4],
                          RV_TO_KEY[5],
                          values[5]);

        hw.seed.PrintLine("K%d=%.3f K%d=%.3f K%d=%.3f",
                          RV_TO_KEY[6],
                          values[6],
                          RV_TO_KEY[7],
                          values[7],
                          RV_TO_KEY[8],
                          values[8]);

        hw.seed.PrintLine("---");
        System::Delay(250);
    }
}
