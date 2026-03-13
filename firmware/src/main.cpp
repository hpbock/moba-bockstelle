#include <Arduino.h>
#include <LocoNet.h> // LocoNet-Library einbinden

#include "config.hpp"

#include "push-button.hpp" // Klasse für die Tasterabfrage

#include "shifted-io.hpp"

#include "mode.hpp" // Basisklasse für die Betriebsmodi
#include "mode-operating.hpp"
#include "mode-programming.hpp"
#include "mode-select-accessory-address.hpp"
#include "mode-select-accessory-type.hpp"

#include "occupancy-detector.hpp"

// ATMEL ATTINY84 / ARDUINO
//
//                           +-\/-+
//                     VCC  1|    |14  GND
//             (D  0)  PB0  2|    |13  AREF (D 10)
//             (D  1)  PB1  3|    |12  PA1  (D  9)
//                     PB3  4|    |11  PA2  (D  8)
//  PWM  INT0  (D  2)  PB2  5|    |10  PA3  (D  7)  LN_tx
//  PWM        (D  3)  PA7  6|    |9   PA4  (D  6)
//  PWM        (D  4)  PA6  7|    |8   PA5  (D  5)        PWM
//                           +----+

#define LOCONET_TX_PIN 7

#define DATA (10)
#define CLOCK (9)
#define LATCH (8)

#define BOD_ENTER (0)
#define BOD_IN (1)

ShiftedIO shiftedIO(DATA, CLOCK, LATCH);

PushButton pushButton(2); // Taster an Pin 2

FourAspects mainSignalFourAspects = {M_RED, M_GRN, M_GRN | M_YEL, M_RED | M_WHT}; // Hauptsignal vier Aspekte
TwoAspects mainSignalTwoAspects = {M_RED, M_GRN};                                 // Hauptsignal zwei Aspekte
Outputs mainSignalOutputs = {0b00000001, 0b00000010, 0b00000100, 0b00001000};     // Hauptsignal Ausgänge
AccessoryHal mainSignalHal = {mainSignalFourAspects, mainSignalTwoAspects, mainSignalOutputs};

FourAspects preSignalFourAspects = {PT_YEL | PB_YEL, PT_GRN | PB_GRN, PT_YEL | PB_GRN, PT_YEL | PB_YEL}; // Vorsignal vier Aspekte
TwoAspects preSignalTwoAspects = {PT_YEL, PT_GRN};                                                       // Vorsignal zwei Aspekte
Outputs preSignalOutputs = {0b00010000, 0b00100000, 0b01000000, 0b10000000};                             // Vorsignal Ausgänge
AccessoryHal preSignalHal = {preSignalFourAspects, preSignalTwoAspects, preSignalOutputs};

Accessory preSignal(preSignalHal, &eeSVRec.SvPreSignalConfig);
Accessory mainSignal(mainSignalHal, &eeSVRec.SvMainSignalConfig, &preSignal);

OperatingMode operatingModeInstance(&pushButton, &mainSignal, &preSignal, &shiftedIO);
Mode *modeOperate = &operatingModeInstance;

ModeSelectAccessoryAddress modeSelectPreSignalAddressInstance(&pushButton, &shiftedIO, preSignal, modeOperate);
Mode *modeSelectPreSignalAddress = &modeSelectPreSignalAddressInstance;

ModeSelectAccessoryType modeSelectPreSignalTypeInstance(&pushButton, &shiftedIO, preSignal, modeSelectPreSignalAddress);
Mode *modeSelectPreSignalType = &modeSelectPreSignalTypeInstance;

ModeSelectAccessoryAddress modeSelectMainSignalAddressInstance(&pushButton, &shiftedIO, mainSignal, modeSelectPreSignalType);
Mode *modeSelectMainSignalAddress = &modeSelectMainSignalAddressInstance;

ModeSelectAccessoryType modeSelectMainSignalTypeInstance(&pushButton, &shiftedIO, mainSignal, modeSelectMainSignalAddress);
Mode *modeSelectMainSignalType = &modeSelectMainSignalTypeInstance;

Mode *currentMode = modeOperate; // Start im Betriebsmodus

OccupancyDetector bodEnter(BOD_ENTER, &eeSVRec.bodEnter, &eeSVRec.SvMainSignalConfig.address[0]);
OccupancyDetector bodIn(BOD_IN, &eeSVRec.bodIn, &eeSVRec.SvMainSignalConfig.address[1]);

uint16_t foo;

void setup()
{
    OSCCAL -= 10;
    LocoNet.init(LOCONET_TX_PIN);
}

void loop()
{
    // LocoNet - Nachrichten abfragen
    lnMsg *LnPacket = LocoNet.receive();
    if (LnPacket)
        LocoNet.processSwitchSensorMessage(LnPacket);

    bodEnter.process();
    bodIn.process();

    pushButton.process(); // Taster abfragen
    Mode *nextMode = currentMode->processState();
    if (nullptr != nextMode)
    {
        currentMode = nextMode;       // Wechsel zum nächsten Modus, falls vorhanden
        currentMode->enterState();    // Den neuen Modus initialisieren
        pushButton.resetLastPushMs(); // Taster-Zeit zurücksetzen, wenn der Modus wechselt
    }
}

void notifySwitchRequest(uint16_t Address, uint8_t Output, uint8_t Direction)
{
    currentMode->notifySwitchRequest(Address, Output, Direction);
}
