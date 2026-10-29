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
        gpio_cfg.speed = daisy::GPIO::Speed::HIGH;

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

/**
 * Daisy-chain driver: shared S0–S3, one ADC pin per board.
 *
 * Use Init() when the host owns ADC exclusively for Bibi.
 * Use InitMux() + BeginAdcPoll()/EndAdcPoll() when sharing ADC with other
 * peripherals (e.g. Daisy Pod onboard pots) — stop the host ADC first.
 */
class Chain
{
  public:
    static constexpr uint8_t kMaxBoards = 5;

    Chain() = default;

    /** Mux select lines only; use BeginAdcPoll/EndAdcPoll around reads. */
    void InitMux(daisy::DaisySeed& seed, const PodPins& selectPins, uint8_t boardCount)
    {
        seed_       = &seed;
        selectPins_ = selectPins;
        boardCount_ = boardCount > kMaxBoards ? kMaxBoards : boardCount;

        daisy::GPIO::Config gpio_cfg;
        gpio_cfg.mode  = daisy::GPIO::Mode::OUTPUT;
        gpio_cfg.pull  = daisy::GPIO::Pull::NOPULL;
        gpio_cfg.speed = daisy::GPIO::Speed::HIGH;

        gpio_cfg.pin = selectPins_.s0;
        s0_.Init(gpio_cfg);
        gpio_cfg.pin = selectPins_.s1;
        s1_.Init(gpio_cfg);
        gpio_cfg.pin = selectPins_.s2;
        s2_.Init(gpio_cfg);
        gpio_cfg.pin = selectPins_.s3;
        s3_.Init(gpio_cfg);

        for(uint8_t b = 0; b < kMaxBoards; ++b)
        {
            adcChannel_[b] = b;
        }
    }

    void Init(daisy::DaisySeed& seed, const PodPins& selectPins, const daisy::Pin* adcPins, uint8_t boardCount)
    {
        InitMux(seed, selectPins, boardCount);

        daisy::AdcChannelConfig adc_cfg[kMaxBoards];
        for(uint8_t b = 0; b < boardCount_; ++b)
        {
            adcPins_[b] = adcPins[b];
            adc_cfg[b].InitSingle(adcPins[b]);
            adcChannel_[b] = b;
        }
        seed_->adc.Init(adc_cfg, boardCount_);
        seed_->adc.Start();
    }

    void BindBoardAdc(uint8_t boardIndex, uint8_t seedAdcChannelIndex)
    {
        if(boardIndex < kMaxBoards)
        {
            adcChannel_[boardIndex] = seedAdcChannelIndex;
        }
    }

    uint8_t BoardCount() const { return boardCount_; }

    void SelectChannel(uint8_t channel)
    {
        s0_.Write((channel & 0x01) != 0);
        s1_.Write((channel >> 1) & 0x01);
        s2_.Write((channel >> 2) & 0x01);
        s3_.Write((channel >> 3) & 0x01);
        daisy::System::DelayUs(MUX_SETTLE_US);
    }

    float ReadRvFloat(uint8_t boardIndex, uint8_t rvIndex)
    {
        if(boardIndex >= boardCount_ || rvIndex >= POTS_PER_BOARD || seed_ == nullptr)
        {
            return 0.f;
        }
        SelectChannel(MUX_CHANNELS[rvIndex]);
        const uint8_t adc_idx = adcChannel_[boardIndex];
        return seed_->adc.GetFloat(adc_idx);
    }

    void ReadBoardByRvFloat(uint8_t boardIndex, float* values)
    {
        for(uint8_t rv = 0; rv < POTS_PER_BOARD; ++rv)
        {
            values[rv] = ReadRvFloat(boardIndex, rv);
        }
    }

    /** Dedicated multi-board ADC for one poll (host ADC must be stopped first). */
    void BeginAdcPoll(const daisy::Pin* adcPins,
                      uint8_t          boardCount,
                      daisy::AdcHandle::OverSampling ovs = daisy::AdcHandle::OVS_4)
    {
        if(seed_ == nullptr || adcPins == nullptr || boardCount == 0)
        {
            return;
        }
        boardCount_ = boardCount > kMaxBoards ? kMaxBoards : boardCount;
        daisy::AdcChannelConfig adc_cfg[kMaxBoards];
        for(uint8_t b = 0; b < boardCount_; ++b)
        {
            adcPins_[b]    = adcPins[b];
            adcChannel_[b] = b;
            adc_cfg[b].InitSingle(adcPins[b]);
        }
        seed_->adc.Init(adc_cfg, boardCount_, ovs);
        seed_->adc.Start();
        adcPollActive_ = true;
    }

    void EndAdcPoll()
    {
        if(seed_ != nullptr && adcPollActive_)
        {
            seed_->adc.Stop();
            adcPollActive_ = false;
        }
    }

    float ReadBoardFloat(uint8_t boardIndex)
    {
        if(!adcPollActive_ || seed_ == nullptr || boardIndex >= boardCount_)
        {
            return 0.f;
        }
        return seed_->adc.GetFloat(adcChannel_[boardIndex]);
    }

  private:
    daisy::DaisySeed* seed_ = nullptr;
    PodPins             selectPins_{};
    daisy::Pin          adcPins_[kMaxBoards]{};
    uint8_t             adcChannel_[kMaxBoards]{};
    uint8_t             boardCount_ = 0;
    bool                adcPollActive_ = false;
    daisy::GPIO         s0_, s1_, s2_, s3_;
};

} // namespace move_your_bibi
