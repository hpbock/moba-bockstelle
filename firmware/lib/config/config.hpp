#ifndef CONFIG_HPP
#define CONFIG_HPP

#include <Arduino.h>
#include <avr/eeprom.h>

#define BASE (1)

enum AccessoryMode : uint8_t
{
    FOUR_ASPECTS = 0,
    TWO_ASPECTS = 1,
    ACCESSORY = 2,
};

struct AccessoryConfig
{
    AccessoryMode mode;
    uint16_t address[2];
};

struct BodConfig
{
    uint8_t debouncePeriod;        // Debounce Period in 1..255 ms
    uint8_t unoccupiedReportDelay; // Delay (x 100ms) 0..25500 ms before sending a Block Unoccupied Message
};

struct EE_SV_REC
{
    uint16_t SVNodeId;       // SV 3 & 4
    uint16_t SVSerialNumber; // SV 5 & 6
    AccessoryConfig SvMainSignalConfig;
    AccessoryConfig SvPreSignalConfig;
    BodConfig bodEnter;
    BodConfig bodIn;
};

EE_SV_REC EEMEM eeSVRec =
    {
        0x0001, // SV 3 & 4 Node Id
        0x0001, // SV 5 & 6 Serial Number
        {
            FOUR_ASPECTS, // Main Signal Mode
            BASE * 4 - 3, // Main Signal Address
            BASE * 4 - 2,
        },
        {
            FOUR_ASPECTS, // Pre Signal Mode
            BASE * 4 - 1, // Pre Signal Address
            BASE * 4,
        },
        {
            4, // BOD Enter Debounce Period
            20 // BOD Enter Unoccupied Report Delay
        },
        {
            4, // BOD In Debounce Period
            20 // BOD In Unoccupied Report Delay
        }};

#endif // CONFIG_HPP
