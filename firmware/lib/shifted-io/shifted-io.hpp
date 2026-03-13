#ifndef SHIFTED_IO_HPP
#define SHIFTED_IO_HPP

#include <Arduino.h>

class ShiftedIO
{
private:
    uint8_t _dataPin;
    uint8_t _clockPin;
    uint8_t _latchPin;
    uint8_t _currentState;

public:
    ShiftedIO(uint8_t dataPin, uint8_t clockPin, uint8_t latchPin)
        : _dataPin(dataPin), _clockPin(clockPin), _latchPin(latchPin), _currentState(0xff)
    {
        pinMode(_dataPin, OUTPUT);

        pinMode(_clockPin, OUTPUT);
        digitalWrite(_clockPin, HIGH);

        pinMode(_latchPin, OUTPUT);
        digitalWrite(_latchPin, HIGH);

        write(0x00); // Initialize with zero state
    }

    /**
     * @brief Writes a byte to the shifted output.
     *
     * This function writes a byte to the shifted output, updating the state only if it has changed.
     *
     * @param value The byte value to write.
     */
    void write(uint8_t value)
    {
        if (value == _currentState)
            return; // No change, nothing to do

        _currentState = value; // Update the current state after writing

        for (int i = 0; i < 8; ++i)
        {
            digitalWrite(_dataPin, (value & 0x80) ? HIGH : LOW);
            value <<= 1;
            digitalWrite(_clockPin, LOW);
            digitalWrite(_clockPin, HIGH);
        }

        digitalWrite(_latchPin, LOW);
        digitalWrite(_latchPin, HIGH);
    }
};

#endif // SHIFTED_IO_HPP