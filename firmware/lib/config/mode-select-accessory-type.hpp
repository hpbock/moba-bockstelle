#ifndef MODE_SELECT_MAIN_SIGNAL_TYPE_HPP
#define MODE_SELECT_MAIN_SIGNAL_TYPE_HPP

#include <Arduino.h>
#include <LocoNet.h>
#include "shifted-io.hpp"
#include "push-button.hpp"

extern Mode *modeOperate; // Forward declaration of the OperatingMode

class ModeSelectAccessoryType : public Mode
{
private:
    PushButton *pushButton;
    ShiftedIO *shiftedIO;
    AccessoryMode mode;
    Accessory &acc;
    Mode *next;

public:
    ModeSelectAccessoryType(PushButton *pushButton, ShiftedIO *shiftedIO, Accessory &acc, Mode *next)
        : pushButton(pushButton), shiftedIO(shiftedIO), acc(acc), next(next) {}

    void enterState() override
    {
        mode = acc.getMode();
    }

    void setNextMode()
    {
        if (FOUR_ASPECTS == mode)
            mode = TWO_ASPECTS;
        else if (TWO_ASPECTS == mode)
            mode = ACCESSORY;
        else
            mode = FOUR_ASPECTS;

        acc.setMode(mode);
    }

    void displayMode()
    {
        uint8_t outputs = 0x00;
        bool blink = (millis() % 500 < 250);
        switch (mode)
        {
        case FOUR_ASPECTS:
            outputs = blink ? acc.getFourAspectsMask() : 0x00;
            break;
        case TWO_ASPECTS:
            outputs = blink ? acc.getTwoAspectsMask() : 0x00;
            break;
        case ACCESSORY:
        {
            uint8_t mask = acc.getOutputsMask();
            outputs = blink ? mask & 0x55 : mask & 0xAA;
            break;
        }
        default:
            break;
        }
        shiftedIO->write(outputs);
    }

    Mode *processState() override
    {
        displayMode();

        if (pushButton->wasClicked())
            setNextMode();

        if (pushButton->isLongPushed())
            return next;

        if (pushButton->isIdle())
            return modeOperate;

        return nullptr;
    }
};

#endif // MODE_SELECT_MAIN_SIGNAL_TYPE_HPP