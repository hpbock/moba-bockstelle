#ifndef ACCESSORY_HPP
#define ACCESSORY_HPP

#include <Arduino.h>
#include <avr/eeprom.h>

#include <config.hpp>

#define M_RED (0b00000001)
#define M_GRN (0b00000010)
#define M_YEL (0b00000100)
#define M_WHT (0b00001000)
#define PT_YEL (0b00100000)
#define PT_GRN (0b00010000)
#define PB_YEL (0b10000000)
#define PB_GRN (0b01000000)

union FourAspects
{
    uint8_t aspects[4];
    struct
    {
        uint8_t aspect0; // e.g. Hp0
        uint8_t aspect1; // e.g. Hp1
        uint8_t aspect2; // e.g. Hp2
        uint8_t aspect3; // e.g. Sh1
    };
};

union TwoAspects
{
    uint8_t aspects[2];
    struct
    {
        uint8_t aspect0; // e.g. Hp0
        uint8_t aspect1; // e.g. Hp1
    };
};

union Outputs
{
    uint8_t outputs[4];
};

struct AccessoryHal
{
    FourAspects fourAspects;
    TwoAspects twoAspects;
    Outputs outputs;
};

class Accessory
{
private:
    AccessoryConfig *config;
    FourAspects fourAspects;
    uint8_t fourAspectsMask;
    TwoAspects twoAspects;
    uint8_t twoAspectsMask;
    Outputs outputs;
    uint8_t state;
    Accessory *preSignal;
    bool blanked;

    void handleFourAspects(uint8_t index, uint8_t output);

    void handleAccessory(uint8_t index, uint8_t output)
    {
        if (!output)
            state &= ~(outputs.outputs[index]);
        else
        {
            state &= ~(outputs.outputs[(index ^ 1)]); // clear the other output
            state |= (outputs.outputs[index]);
        }
    }

    void handleTwoAspects(uint8_t index, uint8_t output)
    {
        if (1 < index)
            return handleAccessory(index, output);

        if (!output)
        {
            // state &= ~twoAspectsMask;
            return;
        }
        state &= ~twoAspectsMask;
        state |= twoAspects.aspects[index];

        // presignal blanking logic
        if (!preSignal)
            return;

        if (index == 0)
            preSignal->blank();
        else
            preSignal->unblank();
    }

public:
    Accessory(AccessoryHal &hal, AccessoryConfig *config, Accessory *preSignal = nullptr)
        : config(config),
          fourAspects(hal.fourAspects),
          fourAspectsMask(hal.fourAspects.aspect0 | hal.fourAspects.aspect1 | hal.fourAspects.aspect2 | hal.fourAspects.aspect3),
          twoAspects(hal.twoAspects),
          twoAspectsMask(hal.twoAspects.aspect0 | hal.twoAspects.aspect1),
          outputs(hal.outputs),
          state(0),
          preSignal(preSignal),
          blanked(false) {}

    void blank() { blanked = true; }
    void unblank() { blanked = false; }

    uint16_t getFirstAddress() const
    {
        return eeprom_read_word((uint16_t *)&config->address[0]);
    }

    uint16_t getSecondAddress() const
    {
        return eeprom_read_word((uint16_t *)&config->address[1]);
    }

    void setFirstAddress(uint16_t address)
    {
        eeprom_update_word((uint16_t *)&config->address[0], address);
    }

    void setSecondAddress(uint16_t address)
    {
        eeprom_update_word((uint16_t *)&config->address[1], address);
    }

    AccessoryMode getMode() const
    {
        return static_cast<AccessoryMode>(eeprom_read_byte((uint8_t *)&config->mode));
    }

    void setMode(AccessoryMode mode)
    {
        eeprom_update_byte((uint8_t *)&config->mode, static_cast<uint8_t>(mode));
    }

    uint8_t getFourAspectsMask() const
    {
        return fourAspectsMask;
    }

    uint8_t getTwoAspectsMask() const
    {
        return twoAspectsMask;
    }

    uint8_t getOutputsMask() const
    {
        return outputs.outputs[0] | outputs.outputs[1] | outputs.outputs[2] | outputs.outputs[3];
    }

    void notifySwitchRequest(uint16_t Address, uint8_t Output, uint8_t Direction)
    {
        // int addOffset = 0;
        // int index = Address % 4;

        uint16_t addOffset = 0;
        if (getFirstAddress() == Address)
            addOffset = 0;
        else if (getSecondAddress() == Address)
            addOffset = 1;
        else
            return; // Address not recognized

        uint8_t index = addOffset * 2 + (0 == Direction ? 0 : 1);
        AccessoryMode mode = getMode();

        if (FOUR_ASPECTS == mode)
            handleFourAspects(index, Output);
        else if (TWO_ASPECTS == mode)
            handleTwoAspects(index, Output);
        else if (ACCESSORY == mode)
            handleAccessory(index, Output);
    }

    uint8_t applyStateTo(uint8_t value)
    {
        AccessoryMode mode = getMode();
        if (!blanked || ACCESSORY == mode)
            return (value & ~fourAspectsMask) | state;

        if (FOUR_ASPECTS == mode)
            return 0;
        return ((value & ~fourAspectsMask) | state) & ~twoAspectsMask;
    }
};

void Accessory::handleFourAspects(uint8_t index, uint8_t output)
{
    // state = 0;

    if (!output)
        return;

    state = fourAspects.aspects[index];

    if (!preSignal)
        return;

    // presignal blanking logic
    if (index == 0 || index == 3)
        preSignal->blank();
    else
        preSignal->unblank();
}

#endif // ACCESSORY_HPP
