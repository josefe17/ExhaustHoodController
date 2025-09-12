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
    
    controlPanelStatus = AllButtonsReleased;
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
        if (isFirstSpeedButtonShortPressAsserted())
        {
            firstSpeedButtonPressedBuffer = true;
            firstSpeedButtonMultipleModeEnabled = true;
        }
        if (isFirstSpeedButtonLongPressAsserted())
        {
            firstSpeedButtonLongPressPressedBuffer = true;
            firstSpeedButtonMultipleModeEnabled = true;
        }
        if (isSecondSpeedButtonShortPressAsserted())
        {
            secondSpeedButtonPressedBuffer = true;
            secondSpeedButtonMultipleModeEnabled = true;
        }
        if (isSecondSpeedButtonLongPressAsserted())
        {
            secondSpeedButtonLongPressPressedBuffer = true;
            secondSpeedButtonMultipleModeEnabled = true;
        }
        if (isThirdSpeedButtonShortPressAsserted())
        {
            thirdSpeedButtonPressedBuffer = true;
            thirdSpeedButtonMultipleModeEnabled = true;
        }
        if (isThirdSpeedButtonLongPressAsserted())
        {
            thirdSpeedButtonLongPressPressedBuffer = true;
            thirdSpeedButtonMultipleModeEnabled = true;
        }
        if (isLightButtonShortPressAsserted())
        {
            lightButtonPressedBuffer = true;
            lightButtonMultipleModeEnabled = true;
        }
        if (isLightButtonLongPressAsserted())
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
                checkingForMultipleButtonPresses = false;
                firstSpeedButtonMultipleModeEnabled = false;
                secondSpeedButtonMultipleModeEnabled = false;
                thirdSpeedButtonMultipleModeEnabled = false;
                lightButtonMultipleModeEnabled = false;
                voidButtonActionsReleases = true;
            }
        else
        {
            processSingleButton();
            voidButtonActionsReleases = true;
        }
    }
}

	

boolean ButtonControlPanelClass::isFirstSpeedButtonPressed(void)
{

}

boolean ButtonControlPanelClass::isSecondSpeedButtonPressed(void)
{

}

boolean ButtonControlPanelClass::isThirdSpeedButtonPressed(void)
{

}

boolean ButtonControlPanelClass::isLightButtonPressed(void)
{

}

boolean ButtonControlPanelClass::isFirstSpeedButtonLongPressPressed(void)
{

}

boolean ButtonControlPanelClass::isSecondSpeedButtonLongPressPressed(void)
{

}

boolean ButtonControlPanelClass::isThirdSpeedButtonLongPressPressed(void)
{

}

boolean ButtonControlPanelClass::isLightButtonLongPressPressed(void)
{

}
