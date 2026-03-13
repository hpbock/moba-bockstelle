#ifndef OCCUPANCY_DETECTOR_HPP
#define OCCUPANCY_DETECTOR_HPP

#include <Arduino.h>
#include "LocoNet.h"

class OccupancyDetector
{
public:
    OccupancyDetector(uint8_t pin, BodConfig *config, uint16_t *addressConfig) : _pin(pin), config(config), _lastState(2), lastReported(2),
                                                                                 lastChangeMs(0), _addressConfig(addressConfig)
    {
        pinMode(_pin, INPUT_PULLUP); // Set pin as input with pull-up resistor
    }

public:
    void process()
    {
        unsigned long now = millis();
        uint8_t value = digitalRead(_pin);

        if (value != _lastState)
            lastChangeMs = now; // Update the last change timestamp
        _lastState = value;     // Update last state

        if (lastReported != value && now - lastChangeMs > (value == LOW ? getDebouncePeriod() : getUnoccupiedReportDelay()))
        {
            LocoNet.reportSensor(getAddress(), value == LOW ? 1 : 0);
            lastReported = value; // Update last reported state
        }
    };

    uint8_t getDebouncePeriod() const
    {
        return eeprom_read_byte((uint8_t *)&config->debouncePeriod); // Get the debounce period from EEPROM
    }

    uint16_t getUnoccupiedReportDelay() const
    {
        return eeprom_read_byte((uint8_t *)&config->unoccupiedReportDelay) * 100; // Get the unoccupied report delay from EEPROM
    }

    void setAddress(uint16_t address)
    {
        eeprom_update_word(_addressConfig, address); // Save the address to EEPROM
    }

    uint16_t getAddress() const
    {
        return eeprom_read_word(_addressConfig); // Get the address from EEPROM
    }

private:
    uint8_t _pin;
    BodConfig *config;
    uint8_t _lastState, lastReported;
    unsigned long lastChangeMs = 0; // Timestamp of the last change
    uint16_t *_addressConfig;       // Variable to hold the address
};

#endif // OCCUPANCY_DETECTOR_HPP