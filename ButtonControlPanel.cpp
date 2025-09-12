#include "ButtonControlPanel.h"

ButtonControlPanelClass::ButtonControlPanelClass(const uint8_t FIRST_SPEED_BUTTON_PIN, const boolean IS_FIRST_SPEED_BUTTON_ACTIVE_HIGH, const boolean FIRST_SPEED_BUTTON_INTERNAL_PULLUP_ENABLE,
					  const uint8_t SECOND_SPEED_BUTTON_PIN, const boolean IS_SECOND_SPEED_BUTTON_ACTIVE_HIGH, const boolean SECOND_SPEED_BUTTON_INTERNAL_PULLUP_ENABLE,
					  const uint8_t THIRD_SPEED_BUTTON_PIN, const boolean IS_THIRD_SPEED_BUTTON_ACTIVE_HIGH, const boolean THIRD_SPEED_BUTTON_INTERNAL_PULLUP_ENABLE,
					  const uint8_t LIGHT_BUTTON_PIN, const boolean IS_LIGHT_BUTTON_ACTIVE_HIGH, const boolean LIGHT_BUTTON_INTERNAL_PULLUP_ENABLE)
{
	buttonBuffer[1] = DebouncedButtonClass(FIRST_SPEED_BUTTON_PIN, IS_FIRST_SPEED_BUTTON_ACTIVE_HIGH, FIRST_SPEED_BUTTON_INTERNAL_PULLUP_ENABLE, BUTTON_DEBOUNCE_TIME_MS, BUTTON_LONG_PRESS_TIME_MS);
	buttonBuffer[2] = DebouncedButtonClass(SECOND_SPEED_BUTTON_PIN, IS_SECOND_SPEED_BUTTON_ACTIVE_HIGH, SECOND_SPEED_BUTTON_INTERNAL_PULLUP_ENABLE, BUTTON_DEBOUNCE_TIME_MS, BUTTON_LONG_PRESS_TIME_MS);
	buttonBuffer[3] = DebouncedButtonClass(THIRD_SPEED_BUTTON_PIN, IS_THIRD_SPEED_BUTTON_ACTIVE_HIGH, THIRD_SPEED_BUTTON_INTERNAL_PULLUP_ENABLE, BUTTON_DEBOUNCE_TIME_MS, BUTTON_LONG_PRESS_TIME_MS);
	buttonBuffer[0] = DebouncedButtonClass(LIGHT_BUTTON_PIN, IS_LIGHT_BUTTON_ACTIVE_HIGH, LIGHT_BUTTON_INTERNAL_PULLUP_ENABLE, BUTTON_DEBOUNCE_TIME_MS, BUTTON_LONG_PRESS_TIME_MS);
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
}

void ButtonControlPanelClass::FSMRun(void)
{
	for (uint8_t index; index < NUMBER_OF_BUTTONS; ++index)
	{
		buttonBuffer[index].FSMrun();
	}
	voidButtonActionsReleases = false;
	// Race condition for validating actions
	// All buttons shall be either released or long press pressed and still holding
	for (uint8_t index; index < NUMBER_OF_BUTTONS; ++index)
	{
		if (buttonBuffer[index].isButtonHeld() && !buttonBuffer[index].isButtonLongPressPressed())
		{
			voidButtonActionsReleases = true;
		}
	}
	// In any case we capture short presses because otherwise we lose them
	// and they are not simultanous with long presses
	firstSpeedButtonPressedBuffer = buttonBuffer[1].isButtonPressed();
	secondSpeedButtonPressedBuffer = buttonBuffer[2].isButtonPressed();
	thirdSpeedButtonPressedBuffer = buttonBuffer[3].isButtonPressed();
	// Long press flags are only updated when the the flag is already false or that button is released
	if (!(firstSpeedButtonLongPressPressedBuffer && buttonBuffer[1].isButtonHeld()))
	{
		firstSpeedButtonLongPressPressedBuffer = buttonBuffer[1].isButtonLongPressPressed();
	}
	if (!(secondSpeedButtonLongPressPressedBuffer && buttonBuffer[2].isButtonHeld()))
	{
		secondSpeedButtonLongPressPressedBuffer = buttonBuffer[2].isButtonLongPressPressed();
	}
	if (!(thirdSpeedButtonLongPressPressedBuffer && buttonBuffer[3].isButtonHeld()))
	{
		thirdSpeedButtonLongPressPressedBuffer = buttonBuffer[3].isButtonLongPressPressed();
	}
	if (!(lightButtonLongPressPressedBuffer && buttonBuffer[0].isButtonHeld()))
	{
		lightButtonLongPressPressedBuffer = buttonBuffer[0].isButtonLongPressPressed();
	}
	
}

boolean ButtonControlPanelClass::isFirstSpeedButtonHeld(void)
{
	return buttonBuffer[1].isButtonHeld();
}

boolean ButtonControlPanelClass::isSecondSpeedButtonHeld(void)
{
	return buttonBuffer[2].isButtonHeld();
}

boolean ButtonControlPanelClass::isThirdSpeedButtonHeld(void)
{
	return buttonBuffer[3].isButtonHeld();
}

boolean ButtonControlPanelClass::isLightButtonHeld(void);
{
	return buttonBuffer[0].isButtonHeld();
}			

boolean ButtonControlPanelClass::isFirstSpeedButtonPressed(void)
{
	if (voidButtonActionsReleases)
	{
		return false;
	}
	return firstSpeedButtonPressedBuffer;
}

boolean ButtonControlPanelClass::isSecondSpeedButtonPressed(void)
{
	if (voidButtonActionsReleases)
	{
		return false;
	}
	return secondSpeedButtonPressedBuffer;
}

boolean ButtonControlPanelClass::isThirdSpeedButtonPressed(void)
{
	if (voidButtonActionsReleases)
	{
		return false;
	}
	return thirdSpeedButtonPressedBuffer;
}

boolean ButtonControlPanelClass::isLightButtonPressed(void)
{
	if (voidButtonActionsReleases)
	{
		return false;
	}
	return lightButtonPressedBuffer;
}

boolean ButtonControlPanelClass::isFirstSpeedButtonLongPressPressed(void)
{
	if (voidButtonActionsReleases)
	{
		return false;
	}
	return firstSpeedButtonLongPressPressedBuffer;
}

boolean ButtonControlPanelClass::isSecondSpeedButtonLongPressPressed(void)
{
	if (voidButtonActionsReleases)
	{
		return false;
	}
	return secondSpeedButtonLongPressPressedBuffer;
}

boolean ButtonControlPanelClass::isThirdSpeedButtonLongPressPressed(void)
{
	if (voidButtonActionsReleases)
	{
		return false;
	}
	return thirdSpeedButtonLongPressPressedBuffer;
}

boolean ButtonControlPanelClass::isLightButtonLongPressPressed(void)
{
	if (voidButtonActionsReleases)
	{
		return false;
	}
	return lightButtonLongPressPressedBuffer;
}
