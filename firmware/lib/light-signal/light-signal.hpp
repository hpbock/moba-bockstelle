#ifndef SHIFTED_IO_HPP
#define SHIFTED_IO_HPP

#include <Arduino.h>

struct FourAspects
{
    uint8_t aspect[4]; // e.g. HP0
    uint8_t mask;
};

struct TwoAspects
{
    uint8_t aspect[2]; // e.g. HP0
    uint8_t mask;
};

enum SignalMode
{
    /**
     * @brief Full signal with up to four aspects.
     * Two consecutive Loconet addresses are used for the main signal.
     */
    MODE_FULL_SIGNAL = 0x00,
    /**
     * @brief Block signal with two aspects.
     * Only one LocoNet address is used for signal aspects.
     */
    MODE_BLOCK_SIGNAL = 0x01,
};

enum HpSignal
{
    HP0 = 0b00000001,
    HP1 = 0b00000010,
    HP2 = 0b00000110,
    SH1 = 0b00001001,
};

enum VrSignal
{
    VR0 = 0b01010000,
    VR1 = 0b10100000,
    VR2 = 0b10010000
};

class LightSignal
{
private:
    uint8_t base = 0b00000000;
    HpSignal _hpState = HP0;
    VrSignal _vrState = VR0;

public:
    LightSignal() {};
    void setHp0();
    void setHp1();
    void setHp2();
    void setSh1();
    void setVr0();
    void setVr1();
    void setVr2();
    void setBit(uint8_t bit);
    void clearBit(uint8_t bit);

private:
    uint8_t base = 0b00000000;
    HpSignal _hpState = HP0;
    VrSignal _vrState = VR0;
};

#endif