#include "ButtonController.h"

ButtonControllerClass::ButtonControllerClass(const uint8_t FIRST_SPEED_BUTTON_PIN, const boolean IS_FIRST_SPEED_BUTTON_ACTIVE_HIGH, const boolean FIRST_SPEED_BUTTON_INTERNAL_PULLUP_ENABLE,
					  const uint8_t SECOND_SPEED_BUTTON_PIN, const boolean IS_SECOND_SPEED_BUTTON_ACTIVE_HIGH, const boolean SECOND_SPEED_BUTTON_INTERNAL_PULLUP_ENABLE,
					  const uint8_t THIRD_SPEED_BUTTON_PIN, const boolean IS_THIRD_SPEED_BUTTON_ACTIVE_HIGH, const boolean THIRD_SPEED_BUTTON_INTERNAL_PULLUP_ENABLE,
					  const uint8_t LIGHT_BUTTON_PIN, const boolean IS_LIGHT_BUTTON_ACTIVE_HIGH, const boolean LIGHT_BUTTON_INTERNAL_PULLUP_ENABLE)
{
	buttonBuffer[1].buttonInputPin = FIRST_SPEED_BUTTON_PIN;
	buttonBuffer[1].buttonInputPinLogicLevel = IS_FIRST_SPEED_BUTTON_ACTIVE_HIGH;
	buttonBuffer[2].buttonInputPin = SECOND_SPEED_BUTTON_PIN;
	buttonBuffer[2].buttonInputPinLogicLevel = IS_SECOND_SPEED_BUTTON_ACTIVE_HIGH;
	buttonBuffer[3].buttonInputPin = THIRD_SPEED_BUTTON_PIN;
	buttonBuffer[3].buttonInputPinLogicLevel = IS_THIRD_SPEED_BUTTON_ACTIVE_HIGH;
	buttonBuffer[0].buttonInputPin = LIGHT_BUTTON_PIN;
	buttonBuffer[0].buttonInputPinLogicLevel = IS_LIGHT_BUTTON_ACTIVE_HIGH;
	if (FIRST_SPEED_BUTTON_INTERNAL_PULLUP_ENABLE)
	{
		pinMode(FIRST_SPEED_BUTTON_PIN, INPUT_PULLUP);
	}
	else
	{
		pinMode(FIRST_SPEED_BUTTON_PIN, INPUT);
	}
	if (SECOND_SPEED_BUTTON_INTERNAL_PULLUP_ENABLE)
	{
		pinMode(SECOND_SPEED_BUTTON_PIN, INPUT_PULLUP);
	}
	else
	{
		pinMode(SECOND_SPEED_BUTTON_PIN, INPUT);
	}
	if (THIRD_SPEED_BUTTON_INTERNAL_PULLUP_ENABLE)
	{
		pinMode(THIRD_SPEED_BUTTON_PIN, INPUT_PULLUP);
	}
	else
	{
		pinMode(THIRD_SPEED_BUTTON_PIN, INPUT);
	}
	if (LIGHT_BUTTON_INTERNAL_PULLUP_ENABLE)
	{ 
		pinMode(LIGHT_BUTTON_PIN, INPUT_PULLUP);
	}
	else
	{
		pinMode(LIGHT_BUTTON_PIN, INPUT);
	}
}

void ButtonControllerClass::FSMInit(void)
{
	for (uint8_t index; index < NUMBER_OF_BUTTONS; ++index)
	{
		FSMInit(&(buttonBuffer[index]);
	}
}

void ButtonControllerClass::FSMRun(void)
{
	for (uint8_t index; index < NUMBER_OF_BUTTONS; ++index)
	{
		FSMrun(&(buttonBuffer[index]);
	}
}

boolean ButtonControllerClass::isFirstSpeedButtonPressed(void)
{
	return buttonBuffer[1].buttonPressedFlag;
}

boolean ButtonControllerClass::isSecondSpeedButtonPressed(void)
{
	return buttonBuffer[2].buttonPressedFlag;
}

boolean ButtonControllerClass::isThirdSpeedButtonPressed(void)
{
	return buttonBuffer[3].buttonPressedFlag;
}

boolean ButtonControllerClass::isLightButtonPressed(void)
{
	return buttonBuffer[0].buttonPressedFlag;
}

boolean ButtonControllerClass::isFirstSpeedButtonLongPressPressed(void)
{
	return buttonBuffer[1].longPressButtonPressedFlag;
}

boolean ButtonControllerClass::isSecondSpeedButtonLongPressPressed(void)
{
	return buttonBuffer[2].longPressButtonPressedFlag;
}

boolean ButtonControllerClass::isThirdSpeedButtonLongPressPressed(void)
{
	return buttonBuffer[3].longPressButtonPressedFlag;
}

boolean ButtonControllerClass::isLightButtonLongPressPressed(void)
{
	return buttonBuffer[0].longPressButtonPressedFlag;
}

void ButtonControllerClass::FSMInit(ExhaustHoodButtonClass* button)
{
	button -> buttonPressedFlag = false;
	button -> longPressButtonPressedFlag = false;
	button -> buttonDebounceTimerEnabled = false;
	button -> buttonLongPressTimerEnabled = false;
	button -> buttonState = released;
}

void ButtonControllerClass::FSMrun(ExhaustHoodButtonClass* button)
{
	// This is made to avoid writing button -> buttonState each time a transition happens,
	// so a temporary variable is used instead and the button entity state is updated only 
	// once at the end. The effect regarding if it is a Moore or Mealey FSM is the same.
	// However, this has a downside, that is that you are forced to explicity update the 
	// next state at each case, even when you stay at the same one, which can lead to bugs
	// if this is forgotten, as nextState is taking the default initial value, which is unknown.
	ButtonState nextState;
	switch (button -> buttonState)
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
			else
			{
				nextState = longPressReleasedValidationPending;
			}
			clearButtonPresed(button);
			clearButtonLongPressPresed(button);
			break;			
	}
	button -> buttonState = nextState;	
}

boolean ButtonControllerClass::isPinLineAsserted(ExhaustHoodButtonClass* button)
{
	if (button -> buttonInputPinLogicLevel)
	{
		return  (digitalRead(button -> buttonInputPin) == HIGH);
	}
	else
	{
		return  (digitalRead(button -> buttonInputPin) == LOW);
	}
}

boolean ButtonControllerClass::isDebounceTimeoutOver(ExhaustHoodButtonClass* button)
{
	return (millis() >= (button -> buttonDebounceTimeoutValue));
}

boolean ButtonControllerClass::isLongPressTimeoutOver(ExhaustHoodButtonClass* button)
{
	return (millis() >= (button -> buttonLongPressTimeoutValue));
}

void ButtonControllerClass::enableDebounceTimer(ExhaustHoodButtonClass* button)
{
	button -> buttonDebounceTimeoutValue = millis() + BUTTON_DEBOUNCE_TIME_MS;
	button -> buttonDebounceTimerEnabled = true;
}

void ButtonControllerClass::disableDebounceTimer(ExhaustHoodButtonClass* button)
{
	button -> buttonDebounceTimerEnabled = false;
}

void ButtonControllerClass::enableLongPressTimer(ExhaustHoodButtonClass* button)
{
	button -> buttonLongPressTimeoutValue = millis() + BUTTON_DEBOUNCE_TIME_MS;
	button -> buttonLongPressTimerEnabled = true;
}

void ButtonControllerClass::disableLongPressTimer(ExhaustHoodButtonClass* button)
{
	button -> buttonLongPressTimerEnabled = false;
}

void ButtonControllerClass::setButtonPresed(ExhaustHoodButtonClass* button)
{
	button -> buttonPressedFlag = true;
}

void ButtonControllerClass::clearButtonPresed(ExhaustHoodButtonClass* button);
{
	button -> buttonPressedFlag = false;
}

void ButtonControllerClass::setButtonLongPressPresed(ExhaustHoodButtonClass* button)
{
	button -> longPressButtonPressedFlag = true;
}

void ButtonControllerClass::clearButtonLongPressPresed(ExhaustHoodButtonClass* button)
{
	button -> longPressButtonPressedFlag = false;
}