#ifndef MODE_HPP
#define MODE_HPP
#include <Arduino.h>

class Mode
{
public:
    Mode() {}

    virtual void enterState() {}
    virtual Mode *processState() = 0;
    virtual void notifySwitchRequest(uint16_t Address, uint8_t Output, uint8_t Direction) {};

    virtual ~Mode() {}
};

#endif // MODE_HPP
