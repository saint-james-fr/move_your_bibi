#pragma once

#include "daisy_seed.h"
#include "../move_your_bibi_mapping.h"

namespace move_your_bibi
{

/** Default pins when Move Your Bibi J1 is wired to Daisy Pod expansion headers. */
struct PodPins
{
    daisy::Pin s0;
    daisy::Pin s1;
    daisy::Pin s2;
    daisy::Pin s3;
    daisy::Pin adc1;

    static constexpr PodPins Default()
    {
        return {daisy::seed::D7,
                daisy::seed::D8,
                daisy::seed::D9,
                daisy::seed::D10,
                daisy::seed::A1};
    }
};

/**
 * CD74HC4067 driver for Move Your Bibi (manual GPIO + ADC).
 *
 * libDaisy AdcChannelConfig::InitMux() targets CD405x (3 select lines, 8 inputs).
 * This board uses a 4067 with 4 address lines and 9 active channels.
 */
class Board
{
  public:
    Board() = default;

    void Init(daisy::DaisySeed& seed, const PodPins& pins = PodPins::Default())
    {
        seed_ = &seed;
        pins_ = pins;

        daisy::GPIO::Config gpio_cfg;
        gpio_cfg.mode  = daisy::GPIO::Mode::OUTPUT;
        gpio_cfg.pull  = daisy::GPIO::Pull::NOPULL;
        gpio_cfg.speed = daisy::GPIO::Speed::LOW;

        gpio_cfg.pin = pins_.s0;
        s0_.Init(gpio_cfg);
        gpio_cfg.pin = pins_.s1;
        s1_.Init(gpio_cfg);
        gpio_cfg.pin = pins_.s2;
        s2_.Init(gpio_cfg);
        gpio_cfg.pin = pins_.s3;
        s3_.Init(gpio_cfg);

        daisy::AdcChannelConfig adc_cfg;
        adc_cfg.InitSingle(pins_.adc1);
        seed_->adc.Init(&adc_cfg, 1);
        seed_->adc.Start();
    }

    void SelectChannel(uint8_t channel)
    {
        s0_.Write((channel & 0x01) != 0);
        s1_.Write((channel >> 1) & 0x01);
        s2_.Write((channel >> 2) & 0x01);
        s3_.Write((channel >> 3) & 0x01);
        daisy::System::DelayUs(MUX_SETTLE_US);
    }

    uint16_t ReadRawChannel(uint8_t channel)
    {
        SelectChannel(channel);
        return seed_->adc.Get(0);
    }

    float ReadRawChannelFloat(uint8_t channel)
    {
        SelectChannel(channel);
        return seed_->adc.GetFloat(0);
    }

    // rvIndex: 0 = RV1 … 8 = RV9
    uint16_t ReadRv(uint8_t rvIndex) { return ReadRawChannel(MUX_CHANNELS[rvIndex]); }

    float ReadRvFloat(uint8_t rvIndex)
    {
        return ReadRawChannelFloat(MUX_CHANNELS[rvIndex]);
    }

    // keyNumber: silkscreen net K1..K9
    uint16_t ReadKey(uint8_t keyNumber)
    {
        for(uint8_t channel = 0; channel < MUX_CHANNELS_USED; ++channel)
        {
            if(MUX_CHANNEL_TO_KEY[channel] == keyNumber)
            {
                return ReadRawChannel(channel);
            }
        }
        return 0;
    }

    void ReadAllByRv(uint16_t* values)
    {
        for(uint8_t rv = 0; rv < POTS_PER_BOARD; ++rv)
        {
            values[rv] = ReadRv(rv);
        }
    }

    void ReadAllByRvFloat(float* values)
    {
        for(uint8_t rv = 0; rv < POTS_PER_BOARD; ++rv)
        {
            values[rv] = ReadRvFloat(rv);
        }
    }

  private:
    daisy::DaisySeed* seed_ = nullptr;
    PodPins             pins_{};
    daisy::GPIO         s0_, s1_, s2_, s3_;
};

} // namespace move_your_bibi
