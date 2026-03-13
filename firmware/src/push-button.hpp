#ifndef PUSH_BUTTON_HPP
#define PUSH_BUTTON_HPP

#include <Arduino.h>

#define DEBOUNCE_MS (50) // Debounce time in milliseconds

#define LONG_PUSH_MS (2000)    // Long push threshold in milliseconds
#define IDLE_TIMEOUT_MS (8000) // Idle timeout in milliseconds

enum SELECTION_STATE : uint8_t
{
    WAIT_LOW_HIGH,
    WAIT_HIGH_LOW,
};

enum BUTTON_STATES : uint8_t
{
    RELEASED,
    PUSHED,
    BOUNCING,
};

class PushButton
{
private:
    BUTTON_STATES buttonState;
    uint8_t buttonPin;
    unsigned long lastPushMs, lastReleaseMs, lastChangeMs;
    bool _clicked, _pressedActive;

public:
    PushButton(uint8_t buttonPin)
        : buttonState(RELEASED), buttonPin(buttonPin), lastPushMs(0), lastReleaseMs(0), lastChangeMs(0)
    {
        pinMode(buttonPin, INPUT_PULLUP); // Initialize the button pin as input with pull-up resistor
    }

    /**
     * @brief Processes the button state.
     *
     * This function checks the current state of the button and updates the button state accordingly.
     *
     * @param currentTime The current time in milliseconds.
     */
    void process()
    {
        unsigned long currentTime = millis();
        _clicked = false; // Reset clicked state for this cycle
        BUTTON_STATES newState = digitalRead(buttonPin) == LOW ? PUSHED : RELEASED;
        if (newState == buttonState)
            return;

        lastChangeMs = currentTime;
        if (newState == PUSHED)
        {
            lastPushMs = lastChangeMs;
            _pressedActive = true; // Mark as pressed active
        }
        else
        {
            lastReleaseMs = lastChangeMs;
            unsigned long pushedDuration = currentTime - lastPushMs;
            if (_pressedActive && DEBOUNCE_MS < pushedDuration && pushedDuration < LONG_PUSH_MS)
                _clicked = true;
            _pressedActive = false; // Mark as not pressed active
        }

        buttonState = newState;
    };

    BUTTON_STATES getState() const
    {
        return millis() - lastChangeMs < DEBOUNCE_MS ? BOUNCING : buttonState;
    }

    bool isLongPushed() const
    {
        return (buttonState == PUSHED) && LONG_PUSH_MS < getPushedSinceMs();
    }

    bool isIdle() const
    {
        return (RELEASED == buttonState) && (getReleasedSinceMs() > IDLE_TIMEOUT_MS);
    }

    unsigned long getPushedSinceMs() const
    {
        if (buttonState == RELEASED)
            return 0; // If the button is released, return 0

        return millis() - lastPushMs;
    }

    unsigned long getReleasedSinceMs() const
    {
        if (buttonState == PUSHED)
            return 0; // If the button is pushed, return 0

        return millis() - lastReleaseMs;
    }

    bool wasClicked() const
    {
        return _clicked;
    }

    void resetLastPushMs()
    {
        _pressedActive = false; // Reset pressed state
        if (buttonState == PUSHED)
            lastPushMs = millis();
    }
};

#endif // PUSH_BUTTON_HPP
