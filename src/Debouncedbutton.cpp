#include "DebouncedButton.h"

DebouncedButtonClass::DebouncedButtonClass(const uint8_t BUTTON_PIN, const boolean IS_BUTTON_ACTIVE_HIGH, const boolean BUTTON_INTERNAL_PULLUP_ENABLE,
										   const uint32_t BUTTON_CYCLE_TIME_MS, const uint16_t BUTTON_DEBOUNCE_CYCLE_COUNTS)
{										   
	buttonInputPin = BUTTON_PIN;
	buttonInputPinLogicLevel = IS_BUTTON_ACTIVE_HIGH;
	buttonCycleTime = BUTTON_CYCLE_TIME_MS;
	buttonDebounceCycleCounts = BUTTON_DEBOUNCE_CYCLE_COUNTS;
	if (BUTTON_INTERNAL_PULLUP_ENABLE)
	{
		pinMode(BUTTON_PIN, INPUT_PULLUP);
	}
	else
	{
		pinMode(BUTTON_PIN, INPUT);
	}
	// Required to avoid having an unknown state if a read happens prior to initializing the FSM
    buttonCurrentCycleCount = 0;
    buttonLastCycleCount = 0; 
 }


void DebouncedButtonClass::FSMInit(void)
{    
    // Force FSM to run at the first iteration
    buttonCycleTimeCounter =  millis() + buttonCycleTime;
    buttonCurrentCycleCount = 0;
	buttonState = released;
}

void DebouncedButtonClass::FSMrun(void)
{   
    if (checkFSMClockTimeoutAndReload())
    {
        ButtonState nextState;
        copyCurrentToLastPulseCounts();
        switch (buttonState)
        {
            case released:
                if (isPinLineAsserted())
                {
                    enableDebounceTimer();
                    nextState = pressedValidationPending;
                }
                else
                {
                    disableDebounceTimer();
                    nextState = released;
                }
                clearCurrentPulseCounts();
                break;
            case pressedValidationPending:
                if (isDebounceTimeoutOver())
                {
                    disableDebounceTimer();
                    if (isPinLineAsserted())
                    {
                        incrementCurrentPulseCounts();
                        nextState = pressed;
                    }
                    else
                    {
                        clearCurrentPulseCounts();
                        nextState = released;
                    }                    
                }
                else
                {
                    clearCurrentPulseCounts();
                    nextState = pressedValidationPending;
                }
                break;
            case pressed:
                if (isPinLineAsserted())
                {
                    disableDebounceTimer();
                    nextState = pressed;
                }
                else
                {
                    enableDebounceTimer();
                    nextState = releasedValidationPending;
                }            
                incrementCurrentPulseCounts();
                break;
            case releasedValidationPending:
                if (isDebounceTimeoutOver())
                {
                    disableDebounceTimer();
                    if (isPinLineAsserted())
                    {
                        incrementCurrentPulseCounts();
                        nextState = pressed;
                    }
                    else
                    {
                        clearCurrentPulseCounts();
                        nextState = released;
                    }                    
                }
                else
                {
                    incrementCurrentPulseCounts();
                    nextState = releasedValidationPending;
                }
                break;            
        }
        buttonState = nextState;	
        runDebounceTimer();
    }
}

uint16_t DebouncedButtonClass::getButtonCurrentPulseCounts(void)
{
    return buttonCurrentCycleCount;
}

uint16_t DebouncedButtonClass::getButtonLastPulseCounts(void)
{
    return buttonLastCycleCount;
}

boolean DebouncedButtonClass::isPinLineAsserted(void)
{
	if (buttonInputPinLogicLevel)
	{
		return  (digitalRead(buttonInputPin) == HIGH);
	}
	else
	{
		return  (digitalRead(buttonInputPin) == LOW);
	}
}

boolean DebouncedButtonClass::isDebounceTimeoutOver(void)
{
	return (buttonDebounceCycleCounter >= buttonCurrentCycleCount);
}


void DebouncedButtonClass::enableDebounceTimer(void)
{
	buttonDebounceCycleCounter = 0;
	buttonDebounceTimerEnabled = true;
}

void DebouncedButtonClass::disableDebounceTimer(void)
{
	buttonDebounceTimerEnabled = false;
}

void DebouncedButtonClass::clearCurrentPulseCounts(void)
{
    buttonCurrentCycleCount = 0;
}

void DebouncedButtonClass::incrementCurrentPulseCounts(void)
{
    ++buttonCurrentCycleCount;
}

void DebouncedButtonClass::runDebounceTimer(void)
{
    if (buttonDebounceTimerEnabled)
    {
        ++buttonDebounceCycleCounter;
    }
}

void DebouncedButtonClass::copyCurrentToLastPulseCounts(void)
{
    buttonLastCycleCount = buttonCurrentCycleCount;    
}

boolean DebouncedButtonClass::checkFSMClockTimeoutAndReload()
{
    if (millis() > (buttonCycleTimeCounter + buttonCycleTime))
    {
       buttonCycleTimeCounter = millis();
       return true;
    }
    return false;
}
