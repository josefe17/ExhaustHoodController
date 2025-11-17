#include "ButtonControlPanel.h"

ButtonControlPanelClass::ButtonControlPanelClass(const uint8_t FIRST_SPEED_BUTTON_PIN, const boolean IS_FIRST_SPEED_BUTTON_ACTIVE_HIGH, const boolean FIRST_SPEED_BUTTON_INTERNAL_PULLUP_ENABLE,
					  const uint8_t SECOND_SPEED_BUTTON_PIN, const boolean IS_SECOND_SPEED_BUTTON_ACTIVE_HIGH, const boolean SECOND_SPEED_BUTTON_INTERNAL_PULLUP_ENABLE,
					  const uint8_t THIRD_SPEED_BUTTON_PIN, const boolean IS_THIRD_SPEED_BUTTON_ACTIVE_HIGH, const boolean THIRD_SPEED_BUTTON_INTERNAL_PULLUP_ENABLE,
					  const uint8_t LIGHT_BUTTON_PIN, const boolean IS_LIGHT_BUTTON_ACTIVE_HIGH, const boolean LIGHT_BUTTON_INTERNAL_PULLUP_ENABLE)
{
	buttonBuffer[1] = DebouncedButtonClass(FIRST_SPEED_BUTTON_PIN, IS_FIRST_SPEED_BUTTON_ACTIVE_HIGH, FIRST_SPEED_BUTTON_INTERNAL_PULLUP_ENABLE, BUTTON_CYCLE_TIME_MS, BUTTON_DEBOUNCE_CYCLE_COUNTS);
	buttonBuffer[2] = DebouncedButtonClass(SECOND_SPEED_BUTTON_PIN, IS_SECOND_SPEED_BUTTON_ACTIVE_HIGH, SECOND_SPEED_BUTTON_INTERNAL_PULLUP_ENABLE, BUTTON_CYCLE_TIME_MS, BUTTON_DEBOUNCE_CYCLE_COUNTS);
	buttonBuffer[3] = DebouncedButtonClass(THIRD_SPEED_BUTTON_PIN, IS_THIRD_SPEED_BUTTON_ACTIVE_HIGH, THIRD_SPEED_BUTTON_INTERNAL_PULLUP_ENABLE, BUTTON_CYCLE_TIME_MS, BUTTON_DEBOUNCE_CYCLE_COUNTS);
	buttonBuffer[0] = DebouncedButtonClass(LIGHT_BUTTON_PIN, IS_LIGHT_BUTTON_ACTIVE_HIGH, LIGHT_BUTTON_INTERNAL_PULLUP_ENABLE, BUTTON_CYCLE_TIME_MS, BUTTON_DEBOUNCE_CYCLE_COUNTS);
}

void ButtonControlPanelClass::FSMInit(void)
{
	for (uint8_t index; index < NUMBER_OF_BUTTONS; ++index)
	{
		buttonBuffer[index].FSMInit();
	}
	voidButtonActionsReleases = true;
    
	firstSpeedButtonPressedBuffer = false;
	secondSpeedButtonPressedBuffer = false;
	thirdSpeedButtonPressedBuffer = false;
	lightButtonPressedBuffer = false;	
    
	firstSpeedButtonLongPressPressedBuffer = false;
	secondSpeedButtonLongPressPressedBuffer = false;
	thirdSpeedButtonLongPressPressedBuffer = false;
	lightButtonLongPressPressedBuffer = false;
    
    controlPanelStatus = Unavailable;
}

void ButtonControlPanelClass::FSMRun(void)
{
    for (uint8_t index; index < NUMBER_OF_BUTTONS; ++index)
    {
        buttonBuffer[index].FSMrun();
    }
    if (areAllButtonsReleased())
    {
        voidButtonActionsReleases = false;
    }
    if (!voidButtonActionsReleases)
    {
        if ((!isFirstSpeedButtonPressedAlone()) ||
            (!isSecondSpeedButtonPressedAlone()) ||
            (!isThirdSpeedButtonPressedAlone()) ||
            (!isLightButtonPressedAlone()))
        {
            checkingForMultipleButtonPresses = true;
        }
        if (isFirstSpeedButtonShortPressPressed())
        {
            firstSpeedButtonPressedBuffer = true;
            firstSpeedButtonMultipleModeEnabled = true;
        }
        if (isFirstSpeedButtonLongPressPressed())
        {
            firstSpeedButtonLongPressPressedBuffer = true;
            firstSpeedButtonMultipleModeEnabled = true;
        }
        if (isSecondSpeedButtonShortPressPressed())
        {
            secondSpeedButtonPressedBuffer = true;
            secondSpeedButtonMultipleModeEnabled = true;
        }
        if (isSecondSpeedButtonLongPressPressed())
        {
            secondSpeedButtonLongPressPressedBuffer = true;
            secondSpeedButtonMultipleModeEnabled = true;
        }
        if (isThirdSpeedButtonShortPressPressed())
        {
            thirdSpeedButtonPressedBuffer = true;
            thirdSpeedButtonMultipleModeEnabled = true;
        }
        if (isThirdSpeedButtonLongPressPressed())
        {
            thirdSpeedButtonLongPressPressedBuffer = true;
            thirdSpeedButtonMultipleModeEnabled = true;
        }
        if (isLightButtonShortPressPressed())
        {
            lightButtonPressedBuffer = true;
            lightButtonMultipleModeEnabled = true;
        }
        if (isLightButtonLongPressPressed())
        {
            lightButtonLongPressPressedBuffer = true;
            lightButtonMultipleModeEnabled = true;
        }
        if (checkingForMultipleButtonPresses)
        {
            if (isFirstSpeedButtonMultiplePulsationsStatusValid() &&
                isSecondSpeedButtonMultiplePulsationsStatusValid() &&
                isThirdSpeedButtonMultiplePulsationsStatusValid()  &&
                isLightButtonMultiplePulsationsStatusValid())
            {
                processMultipleButtons();
                firstSpeedButtonPressedBuffer = false;
                secondSpeedButtonPressedBuffer = false;
                thirdSpeedButtonPressedBuffer = false;
                lightButtonPressedBuffer = false;            
                firstSpeedButtonLongPressPressedBuffer = false;
                secondSpeedButtonLongPressPressedBuffer = false;
                thirdSpeedButtonLongPressPressedBuffer = false;
                lightButtonLongPressPressedBuffer = false;
                checkingForMultipleButtonPresses = false;
                firstSpeedButtonMultipleModeEnabled = false;
                secondSpeedButtonMultipleModeEnabled = false;
                thirdSpeedButtonMultipleModeEnabled = false;
                lightButtonMultipleModeEnabled = false;
                voidButtonActionsReleases = true;
            }
        }
        else
        {
            processSingleButton();
            firstSpeedButtonPressedBuffer = false;
            secondSpeedButtonPressedBuffer = false;
            thirdSpeedButtonPressedBuffer = false;
            lightButtonPressedBuffer = false;            
            firstSpeedButtonLongPressPressedBuffer = false;
            secondSpeedButtonLongPressPressedBuffer = false;
            thirdSpeedButtonLongPressPressedBuffer = false;
            lightButtonLongPressPressedBuffer = false;
            voidButtonActionsReleases = true;
        }
    }
}


void ButtonControlPanelClass::processSingleButton(void)
{
    controlPanelStatus = AllButtonsReleased;
    if (firstSpeedButtonPressedBuffer)
    {
        controlPanelStatus = FirstSpeedButtonAsserted;
    }
    if (firstSpeedButtonLongPressPressedBuffer)
    {
        controlPanelStatus = FirstSpeedButtonLongPressAsserted;
    }
    if (secondSpeedButtonPressedBuffer)
    {
        controlPanelStatus = SecondSpeedButtonAsserted;
    }
    if (secondSpeedButtonLongPressPressedBuffer)
    {
        controlPanelStatus = SecondSpeedButtonLongPressAsserted;
    }
    if (thirdSpeedButtonPressedBuffer)
    {
        controlPanelStatus = ThirdSpeedButtonAsserted;
    }
    if (thirdSpeedButtonLongPressPressedBuffer)
    {
        controlPanelStatus = ThirdSpeedButtonLongPressAsserted;
    }
    if (lightButtonPressedBuffer)
    {
        controlPanelStatus = LightButtonAsserted;
    }
    if (lightButtonLongPressPressedBuffer)
    {
        controlPanelStatus = LightButtonLongPressAsserted;
    }  
}

void ButtonControlPanelClass::processMultipleButtons(void)
{
    if (firstSpeedButtonLongPressPressedBuffer &&
        secondSpeedButtonLongPressPressedBuffer)
    {
        controlPanelStatus = FirstAndSecondSpeedsButtonsLongPressAsserted;
    }
    if (firstSpeedButtonLongPressPressedBuffer && 
        thirdSpeedButtonLongPressPressedBuffer)
    {
        controlPanelStatus = FirstAndThirdSpeedsButtonsLongPressAsserted;
    }
    if (secondSpeedButtonLongPressPressedBuffer && 
        thirdSpeedButtonLongPressPressedBuffer)
    {
        controlPanelStatus = SecondAndThirdSpeedsButtonsLongPressAsserted;
    }
    if (firstSpeedButtonLongPressPressedBuffer &&
        secondSpeedButtonLongPressPressedBuffer &&
        thirdSpeedButtonLongPressPressedBuffer)
    {
        controlPanelStatus = FirstSecondAndThirdSpeedsButtonsLongPressAsserted;
    }
    if (firstSpeedButtonLongPressPressedBuffer &&
        lightButtonLongPressPressedBuffer)
    {
        controlPanelStatus = FirstSpeedAndLightButtonsLongPressAsserted;
    }
    if (secondSpeedButtonLongPressPressedBuffer && 
        lightButtonLongPressPressedBuffer)
    {
        controlPanelStatus = SecondSpeedAndLightButtonsLongPressAsserted;
    }    
    if (thirdSpeedButtonLongPressPressedBuffer &&
        lightButtonLongPressPressedBuffer)
    {
        controlPanelStatus = ThirdSpeedAndLightButtonsLongPressAsserted;
    }
    if (firstSpeedButtonLongPressPressedBuffer &&
        secondSpeedButtonLongPressPressedBuffer &&
        lightButtonLongPressPressedBuffer)
    {
        controlPanelStatus = FirstSecondSpeedsAndLightButtonsLongPressAsserted;
    }
    if (firstSpeedButtonLongPressPressedBuffer && 
        thirdSpeedButtonLongPressPressedBuffer &&
        lightButtonLongPressPressedBuffer)
    {
        controlPanelStatus = FirstThirdSpeedsAndLightButtonsLongPressAsserted;
    }
    if (secondSpeedButtonLongPressPressedBuffer && 
        thirdSpeedButtonLongPressPressedBuffer &&
        lightButtonLongPressPressedBuffer)
    {
        controlPanelStatus = SecondThirdSpeedsAndLightButtonsLongPressAsserted;
    }
    if (firstSpeedButtonLongPressPressedBuffer &&
        secondSpeedButtonLongPressPressedBuffer &&
        thirdSpeedButtonLongPressPressedBuffer &&
        lightButtonLongPressPressedBuffer)
    {
        controlPanelStatus = FirstSecondThirdSpeedsAndLightButtonsLongPressAsserted;
    }    
        
}

boolean ButtonControlPanelClass::areAllButtonsReleased(void)
{
    return (buttonBuffer[1].getButtonCurrentPulseCounts() == 0 && 
            buttonBuffer[2].getButtonCurrentPulseCounts() == 0 && 
            buttonBuffer[3].getButtonCurrentPulseCounts() == 0 && 
            buttonBuffer[0].getButtonCurrentPulseCounts() == 0);
}
    
boolean ButtonControlPanelClass::isFirstSpeedButtonPressedAlone(void)
{
    if (buttonBuffer[1].getButtonCurrentPulseCounts() >= NUMBER_OF_CYCLES_TO_START_MONITORING_MULTIPLE_BUTTONS_PRESSED && 
        (buttonBuffer[2].getButtonCurrentPulseCounts() > 0 || buttonBuffer[3].getButtonCurrentPulseCounts() > 0 || buttonBuffer[0].getButtonCurrentPulseCounts() > 0))
    {
      firstSpeedButtonMultipleModeEnabled = true;
    }
    return firstSpeedButtonMultipleModeEnabled;    
}

boolean ButtonControlPanelClass::isSecondSpeedButtonPressedAlone(void)
{
    if (buttonBuffer[2].getButtonCurrentPulseCounts() >= NUMBER_OF_CYCLES_TO_START_MONITORING_MULTIPLE_BUTTONS_PRESSED && 
        (buttonBuffer[1].getButtonCurrentPulseCounts() > 0 || buttonBuffer[3].getButtonCurrentPulseCounts() > 0 || buttonBuffer[0].getButtonCurrentPulseCounts() > 0))
    {
      secondSpeedButtonMultipleModeEnabled = true;
    }
    return secondSpeedButtonMultipleModeEnabled;    
}
        
boolean ButtonControlPanelClass::isThirdSpeedButtonPressedAlone(void)
{
    if (buttonBuffer[3].getButtonCurrentPulseCounts() >= NUMBER_OF_CYCLES_TO_START_MONITORING_MULTIPLE_BUTTONS_PRESSED && 
        (buttonBuffer[1].getButtonCurrentPulseCounts() > 0 || buttonBuffer[2].getButtonCurrentPulseCounts() > 0 || buttonBuffer[0].getButtonCurrentPulseCounts() > 0))
    {
      thirdSpeedButtonMultipleModeEnabled = true;
    }
    return thirdSpeedButtonMultipleModeEnabled;    
}  

boolean ButtonControlPanelClass::isLightButtonPressedAlone(void)
{
    if (buttonBuffer[0].getButtonCurrentPulseCounts() >= NUMBER_OF_CYCLES_TO_START_MONITORING_MULTIPLE_BUTTONS_PRESSED && 
        (buttonBuffer[1].getButtonCurrentPulseCounts() > 0 || buttonBuffer[2].getButtonCurrentPulseCounts() > 0 || buttonBuffer[3].getButtonCurrentPulseCounts() > 0))
    {
      lightButtonMultipleModeEnabled = true;
    }
    return lightButtonMultipleModeEnabled;    
}

boolean ButtonControlPanelClass::isFirstSpeedButtonMultiplePulsationsStatusValid(void)
{
    return !(firstSpeedButtonMultipleModeEnabled &&
            !firstSpeedButtonPressedBuffer &&
            !firstSpeedButtonLongPressPressedBuffer);
}

boolean ButtonControlPanelClass::isSecondSpeedButtonMultiplePulsationsStatusValid(void)
{
    return !(secondSpeedButtonMultipleModeEnabled &&
            !secondSpeedButtonPressedBuffer &&
            !secondSpeedButtonLongPressPressedBuffer);
} 

boolean ButtonControlPanelClass::isThirdSpeedButtonMultiplePulsationsStatusValid(void)
{
    return !(thirdSpeedButtonMultipleModeEnabled &&
            !thirdSpeedButtonPressedBuffer &&
            !thirdSpeedButtonLongPressPressedBuffer);
} 

boolean ButtonControlPanelClass::isLightButtonMultiplePulsationsStatusValid(void)
{
    return !(lightButtonMultipleModeEnabled &&
            !lightButtonPressedBuffer &&
            !lightButtonLongPressPressedBuffer);
} 

boolean ButtonControlPanelClass::isFirstSpeedButtonShortPressPressed(void)
{
    return (buttonBuffer[1].getButtonCurrentPulseCounts() == 0 &&
            buttonBuffer[1].getButtonLastPulseCounts() >= MINIMUM_COUNT_FOR_SHORT_PRESS &&
            buttonBuffer[1].getButtonLastPulseCounts() < MAXIMUM_COUNT_FOR_SHORT_PRESS);    
}

boolean ButtonControlPanelClass::isSecondSpeedButtonShortPressPressed(void)
{
    return (buttonBuffer[2].getButtonCurrentPulseCounts() == 0 &&
            buttonBuffer[2].getButtonLastPulseCounts() >= MINIMUM_COUNT_FOR_SHORT_PRESS &&
            buttonBuffer[2].getButtonLastPulseCounts() < MAXIMUM_COUNT_FOR_SHORT_PRESS);  
}

boolean ButtonControlPanelClass::isThirdSpeedButtonShortPressPressed(void)
{
    return (buttonBuffer[3].getButtonCurrentPulseCounts() == 0 &&
            buttonBuffer[3].getButtonLastPulseCounts() >= MINIMUM_COUNT_FOR_SHORT_PRESS &&
            buttonBuffer[3].getButtonLastPulseCounts() < MAXIMUM_COUNT_FOR_SHORT_PRESS);   
}

boolean ButtonControlPanelClass::isLightButtonShortPressPressed(void)
{
    return (buttonBuffer[0].getButtonCurrentPulseCounts() == 0 &&
            buttonBuffer[0].getButtonLastPulseCounts() >= MINIMUM_COUNT_FOR_SHORT_PRESS &&
            buttonBuffer[0].getButtonLastPulseCounts() < MAXIMUM_COUNT_FOR_SHORT_PRESS);   
}

boolean ButtonControlPanelClass::isFirstSpeedButtonLongPressPressed(void)
{
    return (buttonBuffer[1].getButtonCurrentPulseCounts() >= MINIMUM_COUNT_FOR_LONG_PRESS); 
}

boolean ButtonControlPanelClass::isSecondSpeedButtonLongPressPressed(void)
{
    return (buttonBuffer[2].getButtonCurrentPulseCounts() >= MINIMUM_COUNT_FOR_LONG_PRESS);   
}

boolean ButtonControlPanelClass::isThirdSpeedButtonLongPressPressed(void)
{
    return (buttonBuffer[3].getButtonCurrentPulseCounts() >= MINIMUM_COUNT_FOR_LONG_PRESS);   
}

boolean ButtonControlPanelClass::isLightButtonLongPressPressed(void)
{
    return (buttonBuffer[0].getButtonCurrentPulseCounts() >= MINIMUM_COUNT_FOR_LONG_PRESS);   
}

boolean ButtonControlPanelClass::areAllButtonsReleasedAsserted(void)
{
    if (controlPanelStatus == AllButtonsReleased)
    {
        controlPanelStatus = Unavailable;
        return true;
    }
    return false;
}

boolean ButtonControlPanelClass::isFirstSpeedButtonAsserted(void)
{
    if (controlPanelStatus == FirstSpeedButtonAsserted)
    {
        controlPanelStatus = Unavailable;
        return true;
    }
    return false;
}

boolean ButtonControlPanelClass::isSecondSpeedButtonAsserted(void)
{
    if (controlPanelStatus == SecondSpeedButtonAsserted)
    {
        controlPanelStatus = Unavailable;
        return true;
    }
    return false;
}

boolean ButtonControlPanelClass::isThirdSpeedButtonAsserted(void)
{
    if (controlPanelStatus == ThirdSpeedButtonAsserted)
    {
        controlPanelStatus = Unavailable;
        return true;
    }
    return false;
}

boolean ButtonControlPanelClass::isLightButtonAsserted(void)
{
    if (controlPanelStatus == LightButtonAsserted)
    {
        controlPanelStatus = Unavailable;
        return true;
    }
    return false;
}

boolean ButtonControlPanelClass::isFirstSpeedButtonLongPressAsserted(void)
{
    if (controlPanelStatus == FirstSpeedButtonLongPressAsserted)
    {
        controlPanelStatus = Unavailable;
        return true;
    }
    return false;
}

boolean ButtonControlPanelClass::isSecondSpeedButtonLongPressAsserted(void)
{
    if (controlPanelStatus == SecondSpeedButtonLongPressAsserted)
    {
        controlPanelStatus = Unavailable;
        return true;
    }
    return false;    
}

boolean ButtonControlPanelClass::isThirdSpeedButtonLongPressAsserted(void)
{
    if (controlPanelStatus == ThirdSpeedButtonLongPressAsserted)
    {
        controlPanelStatus = Unavailable;
        return true;
    }
    return false;
}

boolean ButtonControlPanelClass::isLightButtonLongPressAsserted(void)
{
    if (controlPanelStatus == LightButtonLongPressAsserted)
    {
        controlPanelStatus = Unavailable;
        return true;
    }
    return false;
}

boolean ButtonControlPanelClass::areFirstAndSecondSpeedsButtonsLongPressAsserted(void)
{
    if (controlPanelStatus == FirstAndSecondSpeedsButtonsLongPressAsserted)
    {
        controlPanelStatus = Unavailable;
        return true;
    }
    return false;
}

boolean ButtonControlPanelClass::areFirstAndThirdSpeedsButtonsLongPressAsserted(void)
{
    if (controlPanelStatus == FirstAndThirdSpeedsButtonsLongPressAsserted)
    {
        controlPanelStatus = Unavailable;
        return true;
    }
    return false;
}

boolean ButtonControlPanelClass::areSecondAndThirdSpeedsButtonsLongPressAsserted(void)
{
    if (controlPanelStatus == SecondAndThirdSpeedsButtonsLongPressAsserted)
    {
        controlPanelStatus = Unavailable;
        return true;
    }
    return false;
}

boolean ButtonControlPanelClass::areFirstSecondAndThirdSpeedsButtonsLongPressAsserted(void)
{
    if (controlPanelStatus == FirstSecondAndThirdSpeedsButtonsLongPressAsserted)
    {
        controlPanelStatus = Unavailable;
        return true;
    }
    return false;
}

boolean ButtonControlPanelClass::areFirstSpeedAndLightButtonsLongPressAsserted(void)
{
    if (controlPanelStatus == FirstSpeedAndLightButtonsLongPressAsserted)
    {
        controlPanelStatus = Unavailable;
        return true;
    }
    return false;
}

boolean ButtonControlPanelClass::areSecondSpeedAndLightButtonsLongPressAsserted(void)
{
    if (controlPanelStatus == SecondSpeedAndLightButtonsLongPressAsserted)
    {
        controlPanelStatus = Unavailable;
        return true;
    }
    return false;
}

boolean ButtonControlPanelClass::areThirdSpeedAndLightButtonsLongPressAsserted(void)
{
    if (controlPanelStatus == ThirdSpeedAndLightButtonsLongPressAsserted)
    {
        controlPanelStatus = Unavailable;
        return true;
    }
    return false;
}

boolean ButtonControlPanelClass::areFirstSecondSpeedsAndLightButtonsLongPressAsserted(void)
{
    if (controlPanelStatus == FirstSecondSpeedsAndLightButtonsLongPressAsserted)
    {
        controlPanelStatus = Unavailable;
        return true;
    }
    return false;
}

boolean ButtonControlPanelClass::areFirstThirdSpeedsAndLightButtonsLongPressAsserted(void)
{
    if (controlPanelStatus == FirstThirdSpeedsAndLightButtonsLongPressAsserted)
    {
        controlPanelStatus = Unavailable;
        return true;
    }
    return false;
}

boolean ButtonControlPanelClass::areSecondThirdSpeedsAndLightButtonsLongPressAsserted(void)
{
    if (controlPanelStatus == SecondThirdSpeedsAndLightButtonsLongPressAsserted)
    {
        controlPanelStatus = Unavailable;
        return true;
    }
    return false;
}

boolean ButtonControlPanelClass::areFirstSecondThirdSpeedsAndLightButtonsLongPressAsserted(void)
{
    if (controlPanelStatus == FirstSecondThirdSpeedsAndLightButtonsLongPressAsserted)
    {
        controlPanelStatus = Unavailable;
        return true;
    }
    return false;
}

