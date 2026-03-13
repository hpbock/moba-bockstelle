#ifndef MODE_OPERATING_HPP
#define MODE_OPERATING_HPP

#include "mode.hpp"

#include "push-button.hpp"
#include "accessory.hpp"
#include "shifted-io.hpp"

extern Mode *modeSelectMainSignalType;

class OperatingMode : public Mode
{
private:
    PushButton *pushButton; // Assuming PushButton is a class that handles button presses
    Accessory *one, *two;
    ShiftedIO *shiftedIO; // Assuming ShiftedIO is a class that handles shifted output

public:
    OperatingMode(PushButton *pushButton, Accessory *one, Accessory *two, ShiftedIO *shiftedIO)
        : pushButton(pushButton), one(one), two(two), shiftedIO(shiftedIO) {}

    /**
     * @brief Processes the operating mode.
     *
     * This function processes the operating mode and returns the next mode if necessary.
     *
     * @return A pointer to the next mode or nullptr if no transition is needed.
     */
    Mode *processState()
    {
        uint8_t outputs = one->applyStateTo(two->applyStateTo(0x00)); // Apply the state of both accessories

        shiftedIO->write(outputs); // Write the outputs to the shifted IO

        return pushButton->isLongPushed() ? modeSelectMainSignalType : nullptr; // Switch to programming mode if the button is long pressed
    }

    void notifySwitchRequest(uint16_t Address, uint8_t Output, uint8_t Direction) override
    {
        one->notifySwitchRequest(Address, Output, Direction);
        two->notifySwitchRequest(Address, Output, Direction);
    }

    ~OperatingMode() {}
};

#endif // MODE_OPERATING_HPP
