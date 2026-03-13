#include "light-signal.hpp"

void LightSignal::setHp0()
{
    _hpState = HP0; // Update the hpState to HP0
}

void LightSignal::setHp1()
{
    _hpState = HP1; // Update the hpState to HP1
}

void LightSignal::setHp2()
{
    _hpState = HP2; // Update the hpState to HP2
}

void LightSignal::setSh1()
{
    _hpState = SH1; // Update the hpState to SH1
}

void LightSignal::setVr0()
{
    _vrState = VR0; // Update the vrState to VR0
}

void LightSignal::setVr1()
{
    _vrState = VR1; // Update the vrState to VR1
}

void LightSignal::setVr2()
{
    _vrState = VR2; // Update the vrState to VR2
}

void LightSignal::setBit(uint8_t bit)
{
    base |= 1 << bit;
}

void LightSignal::clearBit(uint8_t bit)
{
    base &= ~(1 << bit);
}
