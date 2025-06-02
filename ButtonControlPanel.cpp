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
}

void ButtonControlPanelClass::FSMRun(void)
{
	for (uint8_t index; index < NUMBER_OF_BUTTONS; ++index)
	{
		buttonBuffer[index].FSMrun();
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
	return buttonBuffer[1].isButtonPressed();
}

boolean ButtonControlPanelClass::isSecondSpeedButtonPressed(void)
{
	return buttonBuffer[2].isButtonPressed();
}

boolean ButtonControlPanelClass::isThirdSpeedButtonPressed(void)
{
	return buttonBuffer[3].isButtonPressed();
}

boolean ButtonControlPanelClass::isLightButtonPressed(void)
{
	return buttonBuffer[0].isButtonPressed();
}

boolean ButtonControlPanelClass::isFirstSpeedButtonLongPressPressed(void)
{
	return buttonBuffer[1].isButtonLongPressPressed();
}

boolean ButtonControlPanelClass::isSecondSpeedButtonLongPressPressed(void)
{
	return buttonBuffer[2].isButtonLongPressPressed();
}

boolean ButtonControlPanelClass::isThirdSpeedButtonLongPressPressed(void)
{
	return buttonBuffer[3].isButtonLongPressPressed();
}

boolean ButtonControlPanelClass::isLightButtonLongPressPressed(void)
{
	return buttonBuffer[0].isButtonLongPressPressed();
}
