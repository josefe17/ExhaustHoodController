#include "DebouncedButton.h"

DebouncedButtonClass::DebouncedButtonClass(const uint8_t BUTTON_PIN, const boolean IS_BUTTON_ACTIVE_HIGH, const boolean BUTTON_INTERNAL_PULLUP_ENABLE,
										   const uint32_t BUTTON_DEBOUNCE_TIME_MS, const uint32_t BUTTON_LONG_PRESS_TIME_MS)
{										   
	buttonInputPin = BUTTON_PIN;
	buttonInputPinLogicLevel = IS_BUTTON_ACTIVE_HIGH;
	buttonDebounceTime = BUTTON_DEBOUNCE_TIME_MS;
	buttonLongPressTime = BUTTON_LONG_PRESS_TIME_MS;
	if (BUTTON_INTERNAL_PULLUP_ENABLE)
	{
		pinMode(BUTTON_PIN, INPUT_PULLUP);
	}
	else
	{
		pinMode(BUTTON_PIN, INPUT);
	}
	// Required to avoid having an unknown state if a read happens prior to initializing the FSM
	buttonPressedFlag = false;
	longPressButtonPressedFlag = false;
}

boolean DebouncedButtonClass::isButtonPressed(void)
{
	return buttonPressedFlag;
}

boolean DebouncedButtonClass::isButtonLongPressPressed(void)
{
	return longPressButtonPressedFlag;
}

void DebouncedButtonClass::FSMInit(void)
{
	buttonPressedFlag = false;
	longPressButtonPressedFlag = false;
	buttonDebounceTimerEnabled = false;
	buttonLongPressTimerEnabled = false;	
	buttonState = released;
}

void DebouncedButtonClass::FSMrun(void)
{
	ButtonState nextState;
	switch (buttonState)
	{
		case released:
			if (isPinLineAsserted(button))
			{
				enableDebounceTimer(button);
				nextState = pressedValidationPending;
			}
			else
			{
				nextState = released;
			}			
			clearButtonPresed(button);
			clearButtonLongPressPresed(button);
			// This is the crucial part.
			break;
		case pressedValidationPending:
			if (isDebounceTimeoutOver(button))
			{
				if (isPinLineAsserted(button))
				{
					enableLongPressTimer(button);
					nextState = pressed;
				}
				else
				{
					disableLongPressTimer(button);
					nextState = released;
				}
				disableDebounceTimer(button);
			}
			else
			{
				nextState = pressedValidationPending;
			}
			clearButtonPresed(button);
			clearButtonLongPressPresed(button);
			break;
		case pressed:
			if (isPinLineAsserted(button))
			{
				if (isLongPressTimeoutOver(button))
				{
					disableLongPressTimer(button);
					setButtonLongPressPresed(button);
					nextState = longPressPressed;
				}
				else
				{
					clearButtonLongPressPresed(button);
					nextState = pressed;
				}
				clearButtonPresed(button);
			}
			else
			{
				enableDebounceTimer(button);
				clearButtonPresed(button);
				clearButtonLongPressPresed(button);
				nextState = releasedValidationPending;
			}
			break;
		case longPressPressed:
			if (isPinLineAsserted(button))
			{
				nextState = longPressPressed;
			}
			else
			{
				enableDebounceTimer(button);
				nextState = longPressReleasedValidationPending;
			}
			clearButtonPresed(button);
			clearButtonLongPressPresed(button);
			break;
		case releasedValidationPending:
			if (isDebounceTimeoutOver(button))
			{
				if (isPinLineAsserted(button))
				{
					if (isLongPressTimeoutOver(button))
					{
						disableDebounceTimer(button);
						disableLongPressTimer(button);
						setButtonLongPressPresed(button);
						nextState = longPressButtonPressedFlag;
					}
					else
					{
						disableDebounceTimer(button);
						clearButtonLongPressPresed(button);						
						nextState = pressed;
					}
					clearButtonPresed(button);
				}
				else
				{
					disableDebounceTimer(button);
					disableLongPressTimer(button);
					setButtonPresed(button);
					clearButtonLongPressPresed(button);
					nextState = released;
				}
			}
			else
			{
				clearButtonPresed(button);
				clearButtonLongPressPresed(button);
				nextState = releasedValidationPending;
			}
			break;
		case longPressReleasedValidationPending:
			if (isDebounceTimeoutOver(button))
			{
				if (isPinLineAsserted(button))
				{
					nextState = longPressPressed;
				}
				else
				{
					nextState = released;
				}
				disableDebounceTimer(button);
			}
			else
			{
				nextState = longPressReleasedValidationPending;
			}
			clearButtonPresed(button);
			clearButtonLongPressPresed(button);
			break;			
	}
	buttonState = nextState;	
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
	return (millis() >= buttonDebounceTimeoutInstant);
}

boolean DebouncedButtonClass::isLongPressTimeoutOver(void)
{
	return (millis() >= buttonLongPressTimeoutInstant);
}

void DebouncedButtonClass::enableDebounceTimer(void)
{
	buttonDebounceTimeoutInstant = millis() + buttonDebounceTime;
	buttonDebounceTimerEnabled = true;
}

void DebouncedButtonClass::disableDebounceTimer(void)
{
	buttonDebounceTimerEnabled = false;
}

void DebouncedButtonClass::enableLongPressTimer(void)
{
	buttonLongPressTimeoutInstant = millis() + buttonLongPressTime;
	buttonLongPressTimerEnabled = true;
}

void DebouncedButtonClass::disableLongPressTimer(void)
{
	buttonLongPressTimerEnabled = false;
}

void DebouncedButtonClass::setButtonPresed(void)
{
	buttonPressedFlag = true;
}

void DebouncedButtonClass::clearButtonPresed(void);
{
	buttonPressedFlag = false;
}

void DebouncedButtonClass::setButtonLongPressPresed(void)
{
	longPressButtonPressedFlag = true;
}

void DebouncedButtonClass::clearButtonLongPressPresed(void)
{
	longPressButtonPressedFlag = false;
}