#include "ButtonControlPanel.h"
#include "Debouncedbutton.h"

ButtonControlPanelClass::ButtonControlPanelClass(const uint8_t FIRST_SPEED_BUTTON_PIN, const boolean IS_FIRST_SPEED_BUTTON_ACTIVE_HIGH, const boolean FIRST_SPEED_BUTTON_INTERNAL_PULLUP_ENABLE,
					  const uint8_t SECOND_SPEED_BUTTON_PIN, const boolean IS_SECOND_SPEED_BUTTON_ACTIVE_HIGH, const boolean SECOND_SPEED_BUTTON_INTERNAL_PULLUP_ENABLE,
					  const uint8_t THIRD_SPEED_BUTTON_PIN, const boolean IS_THIRD_SPEED_BUTTON_ACTIVE_HIGH, const boolean THIRD_SPEED_BUTTON_INTERNAL_PULLUP_ENABLE,
					  const uint8_t LIGHT_BUTTON_PIN, const boolean IS_LIGHT_BUTTON_ACTIVE_HIGH, const boolean LIGHT_BUTTON_INTERNAL_PULLUP_ENABLE)
{ 
	FirstSpeedButton = DebouncedButtonClass(FIRST_SPEED_BUTTON_PIN, IS_FIRST_SPEED_BUTTON_ACTIVE_HIGH, FIRST_SPEED_BUTTON_INTERNAL_PULLUP_ENABLE, BUTTON_CYCLE_TIME_MS, BUTTON_DEBOUNCE_CYCLE_COUNTS);
	SecondSpeedButton = DebouncedButtonClass(SECOND_SPEED_BUTTON_PIN, IS_SECOND_SPEED_BUTTON_ACTIVE_HIGH, SECOND_SPEED_BUTTON_INTERNAL_PULLUP_ENABLE, BUTTON_CYCLE_TIME_MS, BUTTON_DEBOUNCE_CYCLE_COUNTS);
	ThirdSpeedButton = DebouncedButtonClass(THIRD_SPEED_BUTTON_PIN, IS_THIRD_SPEED_BUTTON_ACTIVE_HIGH, THIRD_SPEED_BUTTON_INTERNAL_PULLUP_ENABLE, BUTTON_CYCLE_TIME_MS, BUTTON_DEBOUNCE_CYCLE_COUNTS);
	LightButton = DebouncedButtonClass(LIGHT_BUTTON_PIN, IS_LIGHT_BUTTON_ACTIVE_HIGH, LIGHT_BUTTON_INTERNAL_PULLUP_ENABLE, BUTTON_CYCLE_TIME_MS, BUTTON_DEBOUNCE_CYCLE_COUNTS);
}

void ButtonControlPanelClass::FSMInit(void)
{
    FirstSpeedButton.FSMInit();
    SecondSpeedButton.FSMInit();
    ThirdSpeedButton.FSMInit();
    LightButton.FSMInit();
    controlPanelStatus = Unavailable;
	releasePending = true;    
}

void ButtonControlPanelClass::FSMRun(void)
{
    FirstSpeedButton.FSMrun();
    SecondSpeedButton.FSMrun();
    ThirdSpeedButton.FSMrun();
    LightButton.FSMrun();   
    
    if (!releasePending)
    {    
        if (FirstSpeedButton.getButtonCurrentPulseCounts() >= MINIMUM_COUNT_FOR_LONG_PRESS &&
            SecondSpeedButton.getButtonCurrentPulseCounts() >= MINIMUM_COUNT_FOR_LONG_PRESS && 
            ThirdSpeedButton.getButtonCurrentPulseCounts() >= MINIMUM_COUNT_FOR_LONG_PRESS &&
            LightButton.getButtonCurrentPulseCounts() >= MINIMUM_COUNT_FOR_LONG_PRESS)
        {
            controlPanelStatus = FirstSecondThirdSpeedsAndLightButtonsLongPressPressed;
            releasePending = true;
            return;
        }

        if (FirstSpeedButton.getButtonCurrentPulseCounts() >= MINIMUM_COUNT_FOR_LONG_PRESS &&
            SecondSpeedButton.getButtonCurrentPulseCounts() >= MINIMUM_COUNT_FOR_LONG_PRESS && 
            ThirdSpeedButton.getButtonCurrentPulseCounts() >= MINIMUM_COUNT_FOR_LONG_PRESS && 
            LightButton.getButtonCurrentPulseCounts() < NUMBER_OF_CYCLES_TO_START_MONITORING_MULTIPLE_BUTTONS_PRESSED)
        {
            controlPanelStatus = FirstSecondAndThirdSpeedsButtonsLongPressPressed;
            releasePending = true;
            return;
        }
        
        if (FirstSpeedButton.getButtonCurrentPulseCounts() >= MINIMUM_COUNT_FOR_LONG_PRESS &&
            ThirdSpeedButton.getButtonCurrentPulseCounts() >= MINIMUM_COUNT_FOR_LONG_PRESS &&
            LightButton.getButtonCurrentPulseCounts() >= MINIMUM_COUNT_FOR_LONG_PRESS &&
            SecondSpeedButton.getButtonCurrentPulseCounts() < NUMBER_OF_CYCLES_TO_START_MONITORING_MULTIPLE_BUTTONS_PRESSED)
        {
            controlPanelStatus = FirstThirdSpeedsAndLightButtonsLongPressPressed;
            releasePending = true;
            return;
        }
        
        if (FirstSpeedButton.getButtonCurrentPulseCounts() >= MINIMUM_COUNT_FOR_LONG_PRESS &&
            SecondSpeedButton.getButtonCurrentPulseCounts() >= MINIMUM_COUNT_FOR_LONG_PRESS && 
            LightButton.getButtonCurrentPulseCounts() >= MINIMUM_COUNT_FOR_LONG_PRESS && 
            ThirdSpeedButton.getButtonCurrentPulseCounts() < NUMBER_OF_CYCLES_TO_START_MONITORING_MULTIPLE_BUTTONS_PRESSED)
        {
            controlPanelStatus = FirstSecondSpeedsAndLightButtonsLongPressPressed;
            releasePending = true;
            return;
        }
        
        if (SecondSpeedButton.getButtonCurrentPulseCounts() >= MINIMUM_COUNT_FOR_LONG_PRESS && 
            ThirdSpeedButton.getButtonCurrentPulseCounts() >= MINIMUM_COUNT_FOR_LONG_PRESS &&
            LightButton.getButtonCurrentPulseCounts() >= MINIMUM_COUNT_FOR_LONG_PRESS && 
            FirstSpeedButton.getButtonCurrentPulseCounts() < NUMBER_OF_CYCLES_TO_START_MONITORING_MULTIPLE_BUTTONS_PRESSED)
        {
            controlPanelStatus = SecondThirdSpeedsAndLightButtonsLongPressPressed;
            releasePending = true;
            return;
        }

        if (FirstSpeedButton.getButtonCurrentPulseCounts() >= MINIMUM_COUNT_FOR_LONG_PRESS)
        {
            if (SecondSpeedButton.getButtonCurrentPulseCounts() >= MINIMUM_COUNT_FOR_LONG_PRESS && 
                LightButton.getButtonCurrentPulseCounts() < NUMBER_OF_CYCLES_TO_START_MONITORING_MULTIPLE_BUTTONS_PRESSED &&
                ThirdSpeedButton.getButtonCurrentPulseCounts() < NUMBER_OF_CYCLES_TO_START_MONITORING_MULTIPLE_BUTTONS_PRESSED)
            {
                controlPanelStatus = FirstAndSecondSpeedsButtonsLongPressPressed;        
                releasePending = true;
                return;
            }
            if (ThirdSpeedButton.getButtonCurrentPulseCounts() >= MINIMUM_COUNT_FOR_LONG_PRESS && 
                SecondSpeedButton.getButtonCurrentPulseCounts() < NUMBER_OF_CYCLES_TO_START_MONITORING_MULTIPLE_BUTTONS_PRESSED &&
                LightButton.getButtonCurrentPulseCounts() < NUMBER_OF_CYCLES_TO_START_MONITORING_MULTIPLE_BUTTONS_PRESSED)
            {
                controlPanelStatus = FirstAndThirdSpeedsButtonsLongPressPressed;
                releasePending = true;
                return;
            }
            if (LightButton.getButtonCurrentPulseCounts() >= MINIMUM_COUNT_FOR_LONG_PRESS &&
                SecondSpeedButton.getButtonCurrentPulseCounts() < NUMBER_OF_CYCLES_TO_START_MONITORING_MULTIPLE_BUTTONS_PRESSED &&
                ThirdSpeedButton.getButtonCurrentPulseCounts() < NUMBER_OF_CYCLES_TO_START_MONITORING_MULTIPLE_BUTTONS_PRESSED)
            {
                controlPanelStatus = FirstSpeedAndLightButtonsLongPressPressed;
                releasePending = true;                
                return;
            }
            if (SecondSpeedButton.getButtonCurrentPulseCounts() < NUMBER_OF_CYCLES_TO_START_MONITORING_MULTIPLE_BUTTONS_PRESSED &&
                ThirdSpeedButton.getButtonCurrentPulseCounts() < NUMBER_OF_CYCLES_TO_START_MONITORING_MULTIPLE_BUTTONS_PRESSED && 
                LightButton.getButtonCurrentPulseCounts() < NUMBER_OF_CYCLES_TO_START_MONITORING_MULTIPLE_BUTTONS_PRESSED)
            {
                controlPanelStatus = FirstSpeedButtonLongPressPressed;
                releasePending = true;
                return;
            }
        }    

        if (SecondSpeedButton.getButtonCurrentPulseCounts() >= MINIMUM_COUNT_FOR_LONG_PRESS)
        {
            if (FirstSpeedButton.getButtonCurrentPulseCounts() >= MINIMUM_COUNT_FOR_LONG_PRESS&&
                ThirdSpeedButton.getButtonCurrentPulseCounts() < NUMBER_OF_CYCLES_TO_START_MONITORING_MULTIPLE_BUTTONS_PRESSED && 
                LightButton.getButtonCurrentPulseCounts() < NUMBER_OF_CYCLES_TO_START_MONITORING_MULTIPLE_BUTTONS_PRESSED)
            {
                controlPanelStatus = FirstAndSecondSpeedsButtonsLongPressPressed;
                releasePending = true;                
                return;
            }
            if (ThirdSpeedButton.getButtonCurrentPulseCounts() >= MINIMUM_COUNT_FOR_LONG_PRESS &&
                FirstSpeedButton.getButtonCurrentPulseCounts() < NUMBER_OF_CYCLES_TO_START_MONITORING_MULTIPLE_BUTTONS_PRESSED &&
                LightButton.getButtonCurrentPulseCounts() < NUMBER_OF_CYCLES_TO_START_MONITORING_MULTIPLE_BUTTONS_PRESSED)
            {
                controlPanelStatus = SecondAndThirdSpeedsButtonsLongPressPressed;        
                releasePending = true;
                return;
            }
            if (LightButton.getButtonCurrentPulseCounts() >= MINIMUM_COUNT_FOR_LONG_PRESS &&
                FirstSpeedButton.getButtonCurrentPulseCounts() < NUMBER_OF_CYCLES_TO_START_MONITORING_MULTIPLE_BUTTONS_PRESSED &&
                ThirdSpeedButton.getButtonCurrentPulseCounts() < NUMBER_OF_CYCLES_TO_START_MONITORING_MULTIPLE_BUTTONS_PRESSED)
            {
                controlPanelStatus = SecondSpeedAndLightButtonsLongPressPressed;        
                releasePending = true;
                return;
            }
            if (FirstSpeedButton.getButtonCurrentPulseCounts() < NUMBER_OF_CYCLES_TO_START_MONITORING_MULTIPLE_BUTTONS_PRESSED &&
                ThirdSpeedButton.getButtonCurrentPulseCounts() < NUMBER_OF_CYCLES_TO_START_MONITORING_MULTIPLE_BUTTONS_PRESSED &&
                LightButton.getButtonCurrentPulseCounts() < NUMBER_OF_CYCLES_TO_START_MONITORING_MULTIPLE_BUTTONS_PRESSED)
            {    
                controlPanelStatus = SecondSpeedButtonLongPressPressed;
                releasePending = true;
                return;
            }
        }
          
        if (ThirdSpeedButton.getButtonCurrentPulseCounts() >= MINIMUM_COUNT_FOR_LONG_PRESS)
        {
            if (FirstSpeedButton.getButtonCurrentPulseCounts() >= MINIMUM_COUNT_FOR_LONG_PRESS && 
                SecondSpeedButton.getButtonCurrentPulseCounts() < NUMBER_OF_CYCLES_TO_START_MONITORING_MULTIPLE_BUTTONS_PRESSED &&
                LightButton.getButtonCurrentPulseCounts() < NUMBER_OF_CYCLES_TO_START_MONITORING_MULTIPLE_BUTTONS_PRESSED)
            {
                controlPanelStatus = FirstAndThirdSpeedsButtonsLongPressPressed;
                releasePending = true;
                return;
            }
            if (SecondSpeedButton.getButtonCurrentPulseCounts() >= MINIMUM_COUNT_FOR_LONG_PRESS &&
                FirstSpeedButton.getButtonCurrentPulseCounts() < NUMBER_OF_CYCLES_TO_START_MONITORING_MULTIPLE_BUTTONS_PRESSED &&
                LightButton.getButtonCurrentPulseCounts() < NUMBER_OF_CYCLES_TO_START_MONITORING_MULTIPLE_BUTTONS_PRESSED)
            {
                controlPanelStatus = SecondAndThirdSpeedsButtonsLongPressPressed;
                releasePending = true;
                return;
            }
            if (LightButton.getButtonCurrentPulseCounts() >= MINIMUM_COUNT_FOR_LONG_PRESS &&
                FirstSpeedButton.getButtonCurrentPulseCounts() < NUMBER_OF_CYCLES_TO_START_MONITORING_MULTIPLE_BUTTONS_PRESSED &&
                SecondSpeedButton.getButtonCurrentPulseCounts() < NUMBER_OF_CYCLES_TO_START_MONITORING_MULTIPLE_BUTTONS_PRESSED)
            {
                controlPanelStatus = ThirdSpeedAndLightButtonsLongPressPressed;
                releasePending = true;
                return;
            }
            if (FirstSpeedButton.getButtonCurrentPulseCounts() < NUMBER_OF_CYCLES_TO_START_MONITORING_MULTIPLE_BUTTONS_PRESSED &&
                SecondSpeedButton.getButtonCurrentPulseCounts() < NUMBER_OF_CYCLES_TO_START_MONITORING_MULTIPLE_BUTTONS_PRESSED &&
                LightButton.getButtonCurrentPulseCounts() < NUMBER_OF_CYCLES_TO_START_MONITORING_MULTIPLE_BUTTONS_PRESSED)
            {
                controlPanelStatus = ThirdSpeedButtonLongPressPressed;
                releasePending = true;
                return;
            }
        }
        
        if (LightButton.getButtonCurrentPulseCounts() >= MINIMUM_COUNT_FOR_LONG_PRESS)
        {
            if (FirstSpeedButton.getButtonCurrentPulseCounts() >= MINIMUM_COUNT_FOR_LONG_PRESS &&
                SecondSpeedButton.getButtonCurrentPulseCounts() < NUMBER_OF_CYCLES_TO_START_MONITORING_MULTIPLE_BUTTONS_PRESSED &&
                ThirdSpeedButton.getButtonCurrentPulseCounts() < NUMBER_OF_CYCLES_TO_START_MONITORING_MULTIPLE_BUTTONS_PRESSED)
            {
                controlPanelStatus = FirstSpeedAndLightButtonsLongPressPressed;
                releasePending = true;
                return;
            }
            if (SecondSpeedButton.getButtonCurrentPulseCounts() >= MINIMUM_COUNT_FOR_LONG_PRESS  &&
                FirstSpeedButton.getButtonCurrentPulseCounts() < NUMBER_OF_CYCLES_TO_START_MONITORING_MULTIPLE_BUTTONS_PRESSED &&
                ThirdSpeedButton.getButtonCurrentPulseCounts() < NUMBER_OF_CYCLES_TO_START_MONITORING_MULTIPLE_BUTTONS_PRESSED)
            {
                controlPanelStatus = SecondSpeedAndLightButtonsLongPressPressed;
                releasePending = true;
                return;
            }
            if (ThirdSpeedButton.getButtonCurrentPulseCounts() >= MINIMUM_COUNT_FOR_LONG_PRESS &&
                FirstSpeedButton.getButtonCurrentPulseCounts() < NUMBER_OF_CYCLES_TO_START_MONITORING_MULTIPLE_BUTTONS_PRESSED &&
                SecondSpeedButton.getButtonCurrentPulseCounts() < NUMBER_OF_CYCLES_TO_START_MONITORING_MULTIPLE_BUTTONS_PRESSED)
            {
                controlPanelStatus = ThirdSpeedAndLightButtonsLongPressPressed;
                releasePending = true;
                return;
            }
            if (FirstSpeedButton.getButtonCurrentPulseCounts() < NUMBER_OF_CYCLES_TO_START_MONITORING_MULTIPLE_BUTTONS_PRESSED &&
                SecondSpeedButton.getButtonCurrentPulseCounts() < NUMBER_OF_CYCLES_TO_START_MONITORING_MULTIPLE_BUTTONS_PRESSED &&
                ThirdSpeedButton.getButtonCurrentPulseCounts() < NUMBER_OF_CYCLES_TO_START_MONITORING_MULTIPLE_BUTTONS_PRESSED)
            {    
                controlPanelStatus = LightButtonLongPressPressed;
                releasePending = true;
                return;
            }
        }

        if (FirstSpeedButton.getButtonCurrentPulseCounts() == 0 &&
            FirstSpeedButton.getButtonLastPulseCounts() >= MINIMUM_COUNT_FOR_SHORT_PRESS &&
            FirstSpeedButton.getButtonLastPulseCounts() < MAXIMUM_COUNT_FOR_SHORT_PRESS)
        {           
            controlPanelStatus = FirstSpeedButtonPressed;
            releasePending = true;
            return;
        }

        if (SecondSpeedButton.getButtonCurrentPulseCounts() == 0 &&
            SecondSpeedButton.getButtonLastPulseCounts() >= MINIMUM_COUNT_FOR_SHORT_PRESS &&
            SecondSpeedButton.getButtonLastPulseCounts() < MAXIMUM_COUNT_FOR_SHORT_PRESS)
        {            
            controlPanelStatus = SecondSpeedButtonPressed;
            releasePending = true;
            return;
        }

        if (ThirdSpeedButton.getButtonCurrentPulseCounts() == 0 && 
            ThirdSpeedButton.getButtonLastPulseCounts() >= MINIMUM_COUNT_FOR_SHORT_PRESS &&
            ThirdSpeedButton.getButtonLastPulseCounts() < MAXIMUM_COUNT_FOR_SHORT_PRESS)
        {            
            controlPanelStatus = ThirdSpeedButtonPressed;
            releasePending = true;
            return;
        }

        if (LightButton.getButtonCurrentPulseCounts() == 0 && 
            LightButton.getButtonLastPulseCounts() >= MINIMUM_COUNT_FOR_SHORT_PRESS &&
            LightButton.getButtonLastPulseCounts() < MAXIMUM_COUNT_FOR_SHORT_PRESS)
        {            
            controlPanelStatus = LightButtonPressed;
            releasePending = true;
            return;
        }
    }

    if (FirstSpeedButton.getButtonCurrentPulseCounts() == 0 &&
        SecondSpeedButton.getButtonCurrentPulseCounts() == 0 &&
        ThirdSpeedButton.getButtonCurrentPulseCounts() == 0 &&
        LightButton.getButtonCurrentPulseCounts() == 0 &&
        FirstSpeedButton.getButtonLastPulseCounts() == 0 &&
        SecondSpeedButton.getButtonLastPulseCounts() == 0 &&
        ThirdSpeedButton.getButtonLastPulseCounts() == 0 &&
        LightButton.getButtonLastPulseCounts() == 0)
    {
        controlPanelStatus = AllButtonsReleased;
        releasePending = false;
    }   
} 

boolean ButtonControlPanelClass::areAllButtonsReleasedPressed(void)
{
    if (controlPanelStatus == AllButtonsReleased)
    {
        controlPanelStatus = Unavailable;
        return true;
    }
    return false;
}

boolean ButtonControlPanelClass::isFirstSpeedButtonPressed(void)
{
    if (controlPanelStatus == FirstSpeedButtonPressed)
    {
        controlPanelStatus = Unavailable;
        return true;
    }
    return false;
}

boolean ButtonControlPanelClass::isSecondSpeedButtonPressed(void)
{
    if (controlPanelStatus == SecondSpeedButtonPressed)
    {
        controlPanelStatus = Unavailable;
        return true;
    }
    return false;
}

boolean ButtonControlPanelClass::isThirdSpeedButtonPressed(void)
{
    if (controlPanelStatus == ThirdSpeedButtonPressed)
    {
        controlPanelStatus = Unavailable;
        return true;
    }
    return false;
}

boolean ButtonControlPanelClass::isLightButtonPressed(void)
{
    if (controlPanelStatus == LightButtonPressed)
    {
        controlPanelStatus = Unavailable;
        return true;
    }
    return false;
}

boolean ButtonControlPanelClass::isFirstSpeedButtonLongPressPressed(void)
{
    if (controlPanelStatus == FirstSpeedButtonLongPressPressed)
    {
        controlPanelStatus = Unavailable;
        return true;
    }
    return false;
}

boolean ButtonControlPanelClass::isSecondSpeedButtonLongPressPressed(void)
{
    if (controlPanelStatus == SecondSpeedButtonLongPressPressed)
    {
        controlPanelStatus = Unavailable;
        return true;
    }
    return false;    
}

boolean ButtonControlPanelClass::isThirdSpeedButtonLongPressPressed(void)
{
    if (controlPanelStatus == ThirdSpeedButtonLongPressPressed)
    {
        controlPanelStatus = Unavailable;
        return true;
    }
    return false;
}

boolean ButtonControlPanelClass::isLightButtonLongPressPressed(void)
{
    if (controlPanelStatus == LightButtonLongPressPressed)
    {
        controlPanelStatus = Unavailable;
        return true;
    }
    return false;
}

boolean ButtonControlPanelClass::areFirstAndSecondSpeedsButtonsLongPressPressed(void)
{
    if (controlPanelStatus == FirstAndSecondSpeedsButtonsLongPressPressed)
    {
        controlPanelStatus = Unavailable;
        return true;
    }
    return false;
}

boolean ButtonControlPanelClass::areFirstAndThirdSpeedsButtonsLongPressPressed(void)
{
    if (controlPanelStatus == FirstAndThirdSpeedsButtonsLongPressPressed)
    {
        controlPanelStatus = Unavailable;
        return true;
    }
    return false;
}

boolean ButtonControlPanelClass::areSecondAndThirdSpeedsButtonsLongPressPressed(void)
{
    if (controlPanelStatus == SecondAndThirdSpeedsButtonsLongPressPressed)
    {
        controlPanelStatus = Unavailable;
        return true;
    }
    return false;
}

boolean ButtonControlPanelClass::areFirstSecondAndThirdSpeedsButtonsLongPressPressed(void)
{
    if (controlPanelStatus == FirstSecondAndThirdSpeedsButtonsLongPressPressed)
    {
        controlPanelStatus = Unavailable;
        return true;
    }
    return false;
}

boolean ButtonControlPanelClass::areFirstSpeedAndLightButtonsLongPressPressed(void)
{
    if (controlPanelStatus == FirstSpeedAndLightButtonsLongPressPressed)
    {
        controlPanelStatus = Unavailable;
        return true;
    }
    return false;
}

boolean ButtonControlPanelClass::areSecondSpeedAndLightButtonsLongPressPressed(void)
{
    if (controlPanelStatus == SecondSpeedAndLightButtonsLongPressPressed)
    {
        controlPanelStatus = Unavailable;
        return true;
    }
    return false;
}

boolean ButtonControlPanelClass::areThirdSpeedAndLightButtonsLongPressPressed(void)
{
    if (controlPanelStatus == ThirdSpeedAndLightButtonsLongPressPressed)
    {
        controlPanelStatus = Unavailable;
        return true;
    }
    return false;
}

boolean ButtonControlPanelClass::areFirstSecondSpeedsAndLightButtonsLongPressPressed(void)
{
    if (controlPanelStatus == FirstSecondSpeedsAndLightButtonsLongPressPressed)
    {
        controlPanelStatus = Unavailable;
        return true;
    }
    return false;
}

boolean ButtonControlPanelClass::areFirstThirdSpeedsAndLightButtonsLongPressPressed(void)
{
    if (controlPanelStatus == FirstThirdSpeedsAndLightButtonsLongPressPressed)
    {
        controlPanelStatus = Unavailable;
        return true;
    }
    return false;
}

boolean ButtonControlPanelClass::areSecondThirdSpeedsAndLightButtonsLongPressPressed(void)
{
    if (controlPanelStatus == SecondThirdSpeedsAndLightButtonsLongPressPressed)
    {
        controlPanelStatus = Unavailable;
        return true;
    }
    return false;
}

boolean ButtonControlPanelClass::areFirstSecondThirdSpeedsAndLightButtonsLongPressPressed(void)
{
    if (controlPanelStatus == FirstSecondThirdSpeedsAndLightButtonsLongPressPressed)
    {
        controlPanelStatus = Unavailable;
        return true;
    }
    return false;
}

