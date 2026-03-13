# firmware

## fuses

Enable 8MHz.

```bash
avrdude -c usbtiny -p t84 -U lfuse:w:0xe2:m # CKDIV8 false
avrdude -c usbtiny -p t84 -U hfuse:w:0xd5:m # EESAVE true
```

## diagrams

```plantuml
@startuml
title draft - class diagram

class ModeMachine {
    -operationMode
    -programmingModeClasses[]
    -pushButton
}
note top of ModeMachine
Handles button long push
counter reset and timeout.
end note
ModeMachine::programmingModeClasses o-- Mode
ModeMachine::operationMode o-- OperationMode

class PushButton {
    +getState()
    +getPushedSince()
    +resetLastPushMs()
    +isLongPushed()
}
PushButton -o ModeMachine::pushButton

class OperationMode{
    process()
}
Mode <|-- OperationMode
abstract class Mode {
    +process()
}

class Signal {
    outputPins
    outputMask
    eepromAddress
}

class AccessorySelectionMode {
    -signalType
}
Mode <|-- AccessorySelectionMode
Signal --o AccessorySelectionMode::signalType
AccessorySelectionMode o-- Config

class AccessoryAddressAssignmentMode {}
Mode <|-- AccessoryAddressAssignmentMode

class Accessory {
    -address
    -mode
    -fourAspects
    -twoAspects
    -mask    
    +notifySwRequest()
    +applyStateTo()
}
' object MainSignal
' LightSignal <|-- MainSignal
' object PreSignal
' LightSignal <|-- PreSignal

OperationMode o-- Accessory


class ShiftedOutput {
    -state
}
OperationMode o-- ShiftedOutput
AccessoryAddressAssignmentMode o-- ShiftedOutput
AccessorySelectionMode o-- ShiftedOutput
class Config {
    +getHpMode()
    +setHpMode()
    +getVrMode()
    +setVrMode()
    +notifySvChanged()
}
Accessory o-- Config
@enduml
```

```plantuml
@startuml
title state machine
[*] --> Operation : power on

state SelectMainSignalType {
    state "Hp0/Hp1/Hp2/Sh1" as Sh1
    state "Hp0/Hp1" as Hp1
    state "Accessory" as HpA
    Sh1 -> Hp1
    Hp1 -> HpA
    HpA -> Sh1
}
Operation --> SelectMainSignalType : long button push

state SelectPreSignalType {
    state "Vr0/Vr1/Vr2" as Vr2
    state "Vr0/Vr1" as Vr1
    state "Accessory" as VrA
    Vr2 -> Vr1
    Vr1 -> VrA
    VrA -> Vr2
}

SelectMainSignalType --> Operation : timeout
SelectMainSignalType --> AssignMainSignalAddress : long button push
note top of SelectMainSignalType
advance types via
short button push
end note

AssignMainSignalAddress --> Operation : address learned
AssignMainSignalAddress --> SelectPreSignalType : long button push
note top of AssignMainSignalAddress
learn next received
switch request address
via LocoNet
end note

SelectPreSignalType --> Operation : timeout
SelectPreSignalType --> AssignPreSignalAddress : long button push
note top of SelectPreSignalType
advance types via
short button push
end note

AssignPreSignalAddress --> Operation : address learned
AssignPreSignalAddress --> SelectMainSignalType : long button push
note top of AssignPreSignalAddress
learn next received
switch request address
via LocoNet
end note
@enduml
```

## configuration

```c
enum MODE
{
    FOUR_ASPECTS = 0,
    TWO_ASPECTS = 1,
    ACCESSORY = 2,
};

struct accessory
{
    MODE mode;
    uint8_t aspects[4];
    uint8_t accessory_bits[4]; // e.g. as mask [0b00000100, 0b00001000] or as bit [2, 3]
    // uint8_t accessory_mask[4];
}
```

-----

```plantuml
@startuml
[*] --> Idle

Idle --> Vacant : enable
Idle <-- Vacant : disable


state Occupied {
    Vacant --> occ : bodEnter\nor bodIn
    occ --> green
    note on link
    trigger sensor is set
    next block is free
    signal to Hp1
    end note

    green --> leaving
    note on link
    bodEnter of next block is set
    signal back to Hp0
    end note
    leaving -u-> occ
    note on link
    bodIn of next block is set
    block occupied
    signal back to Hp0
    end note
    leaving -u-> Vacant
    note on link
    bodIn of next block is set
    block unoccupied
    signal back to Hp0
    end note
}
@enduml
```
