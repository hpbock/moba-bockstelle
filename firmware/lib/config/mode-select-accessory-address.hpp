#ifndef MODE_SELECT_MAIN_SIGNAL_ADDRESS_HPP
#define MODE_SELECT_MAIN_SIGNAL_ADDRESS_HPP

#include <Arduino.h>
#include <LocoNet.h>
#include "shifted-io.hpp"
#include "push-button.hpp"

extern Mode *modeOperate; // Forward declaration of the OperatingMode

class ModeSelectAccessoryAddress : public Mode
{
private:
    PushButton *pushButton;
    ShiftedIO *shiftedIO;
    Accessory &acc;
    bool addressReceived;
    uint8_t addressNo;
    AccessoryMode mode;
    Mode *next;

public:
    ModeSelectAccessoryAddress(PushButton *pushButton, ShiftedIO *shiftedIO, Accessory &acc, Mode *next)
        : pushButton(pushButton), shiftedIO(shiftedIO), acc(acc), next(next) {}

    void enterState() override
    {
        addressReceived = false;
        addressNo = 0;
        mode = acc.getMode();
    }

    void toggleAddressNo()
    {
        addressNo ^= 1;
    }

    void displayMode()
    {
        uint8_t outputs;
        uint8_t bar = 0x3333 >> ((millis() / 200) % 4);
        if (mode == FOUR_ASPECTS)
        {
            outputs = acc.getOutputsMask() & bar;
        }
        else
        {
            outputs = (acc.getTwoAspectsMask() ^ (addressNo ? acc.getFourAspectsMask() : 0)) & bar;
        }
        shiftedIO->write(outputs);
    }

    Mode *processState() override
    {
        if (addressReceived)
            return modeOperate;

        displayMode();

        if (pushButton->wasClicked())
            toggleAddressNo();

        if (pushButton->isLongPushed())
            return next;

        if (pushButton->isIdle())
            return modeOperate;

        return nullptr;
    }

    void notifySwitchRequest(uint16_t Address, uint8_t Output, uint8_t Direction) override
    {
        if (!Output)
            return;

        if (mode == FOUR_ASPECTS)
        {
            acc.setFirstAddress(Address);
            acc.setSecondAddress(Address + 1);
        }
        else
        {
            if (addressNo == 0)
                acc.setFirstAddress(Address);
            else
                acc.setSecondAddress(Address);
        }
        addressReceived = true;
    }
};

#endif // MODE_SELECT_MAIN_SIGNAL_ADDRESS_HPP