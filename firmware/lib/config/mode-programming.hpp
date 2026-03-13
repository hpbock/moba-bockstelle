#ifndef MODE_PROGRAMMING_HPP
#define MODE_PROGRAMMING_HPP

#include "mode.hpp"

extern Mode *modeOperate; // Forward declaration of the OperatingMode

class ProgrammingMode : public Mode
{
public:
    ProgrammingMode() {}

    /**
     * @brief Processes the programming mode.
     *
     * This function processes the programming mode and returns the next mode if necessary.
     *
     * @return A pointer to the next mode or nullptr if no transition is needed.
     */
    Mode *processState() override
    {
        // Implement the logic for processing the programming mode here
        // Return nullptr if no transition is needed

        // Example: If a condition is met, switch to another mode
        if (false)              // Replace with actual condition
            return modeOperate; // Assuming no transition is needed

        return nullptr;
    }

    void notifySwitchRequest(uint16_t Address, uint8_t Output, uint8_t Direction) override {}

    ~ProgrammingMode()
    {
    }
};

#endif // MODE_PROGRAMMING_HPP
