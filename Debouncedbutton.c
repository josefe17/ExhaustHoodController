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
	buttonHeldFlag = false;
	buttonPressedFlag = false;
	longPressButtonPressedFlag = false;
}

boolean DebouncedButtonClass::isButtonHeld(void)
{
	return buttonHeldFlag;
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
	buttonHeldFlag = false;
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
			if (isPinLineAsserted())
			{
				enableDebounceTimer();
				nextState = pressedValidationPending;
			}
			else
			{
				nextState = released;
			}
			clearButtonHeld();
			clearButtonPresed();
			clearButtonLongPressPresed();
			// This is the crucial part.
			break;
		case pressedValidationPending:
			if (isDebounceTimeoutOver())
			{
				if (isPinLineAsserted())
				{
					enableLongPressTimer();
					setButtonHeld();
					nextState = pressed;
				}
				else
				{
					disableLongPressTimer();
					clearButtonHeld();
					nextState = released;
				}
				disableDebounceTimer();
			}
			else
			{
				clearButtonHeld();
				nextState = pressedValidationPending;
			}
			clearButtonPresed();
			clearButtonLongPressPresed();
			break;
		case pressed:
			setButtonHeld();
			if (isPinLineAsserted())
			{
				if (isLongPressTimeoutOver())
				{
					disableLongPressTimer();
					setButtonLongPressPresed();
					nextState = longPressPressed;
				}
				else
				{
					clearButtonLongPressPresed();
					nextState = pressed;
				}
				clearButtonPresed();
			}
			else
			{
				enableDebounceTimer();
				clearButtonPresed();
				clearButtonLongPressPresed();
				nextState = releasedValidationPending;
			}
			break;
		case longPressPressed:
			setButtonHeld();
			if (isPinLineAsserted())
			{
				nextState = longPressPressed;
			}
			else
			{
				enableDebounceTimer();
				nextState = longPressReleasedValidationPending;
			}
			clearButtonPresed();
			clearButtonLongPressPresed();
			break;
		case releasedValidationPending:
			setButtonHeld();
			if (isDebounceTimeoutOver())
			{
				if (isPinLineAsserted())
				{
					if (isLongPressTimeoutOver())
					{
						disableDebounceTimer();
						disableLongPressTimer();
						setButtonLongPressPresed();
						nextState = longPressPressed;
					}
					else
					{
						disableDebounceTimer();												
						clearButtonLongPressPresed();
						nextState = pressed;
					}
					clearButtonPresed();
				}
				else
				{
					disableDebounceTimer();
					disableLongPressTimer();					
					setButtonPresed();
					clearButtonLongPressPresed();
					nextState = released;
				}
			}
			else
			{
				clearButtonPresed();
				clearButtonLongPressPresed();
				nextState = releasedValidationPending;
			}
			break;
		case longPressReleasedValidationPending:
			setButtonHeld();
			if (isDebounceTimeoutOver())
			{
				if (isPinLineAsserted())
				{
					nextState = longPressPressed;
				}
				else
				{
					nextState = released;
				}
				disableDebounceTimer();
			}
			else
			{
				nextState = longPressReleasedValidationPending;
			}
			clearButtonPresed();
			clearButtonLongPressPresed();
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

void DebouncedButtonClass::setButtonHeld(void)
{
	buttonHeldFlag = true;
}

void DebouncedButtonClass::clearButtonHeld(void)
{
	buttonHeldFlag = false;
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