#ifndef BUTTONCONTROLLER_H
#define BUTTONCONTROLLER_H

// This controller reads and debounces the exhaust controller buttons.

#include <Arduino.h>

class ButtonControllerClass
{
	public:	
	
	const uint32_t BUTTON_DEBOUNCE_TIME_MS = 250;
	const uint32_t BUTTON_LONG_PRESS_TIME_MS = 800;
	
	ButtonControllerClass(const uint8_t FIRST_SPEED_BUTTON_PIN, const boolean IS_FIRST_SPEED_BUTTON_ACTIVE_HIGH, const boolean FIRST_SPEED_BUTTON_INTERNAL_PULLUP_ENABLE,
						  const uint8_t SECOND_SPEED_BUTTON_PIN, const boolean IS_SECOND_SPEED_BUTTON_ACTIVE_HIGH, const boolean SECOND_SPEED_BUTTON_INTERNAL_PULLUP_ENABLE,
						  const uint8_t THIRD_SPEED_BUTTON_PIN, const boolean IS_THIRD_SPEED_BUTTON_ACTIVE_HIGH, const boolean THIRD_SPEED_BUTTON_INTERNAL_PULLUP_ENABLE,
						  const uint8_t LIGHT_BUTTON_PIN, const boolean IS_LIGHT_BUTTON_ACTIVE_HIGH, const boolean LIGHT_BUTTON_INTERNAL_PULLUP_ENABLE);
							      
	boolean isFirstSpeedButtonPressed(void);
	boolean isSecondSpeedButtonPressed(void);
	boolean isThirdSpeedButtonPressed(void);
	boolean isLightButtonPressed(void);
	
	boolean isFirstSpeedButtonLongPressPressed(void);
	boolean isSecondSpeedButtonLongPressPressed(void);
	boolean isThirdSpeedButtonLongPressPressed(void);
	boolean isLightButtonLongPressPressed(void);
	
	void FSMInit(void);
	void FSMRun(void);
	
	private:
	
	const uint8_t NUMBER_OF_BUTTONS = 4; // LIGHT, 1ST SPEED/ON-OFF, 2ND SPEED, 3RD SPEED
	ExhaustHoodButtonClass[NUMBER_OF_BUTTONS] buttonBuffer;
	
	void FSMInit(ExhaustHoodButtonClass* button);
	void FSMrun(ExhaustHoodButtonClass* button);
	
	// FSM input signals handling.
	boolean isPinLineAsserted(ExhaustHoodButtonClass* button);
	boolean isDebounceTimeoutOver(ExhaustHoodButtonClass* button);
	boolean isLongPressTimeoutOver(ExhaustHoodButtonClass* button);
	// FSM output signals handling.
	void enableDebounceTimer(ExhaustHoodButtonClass* button);
	void disableDebounceTimer(ExhaustHoodButtonClass* button);
	void enableLongPressTimer(ExhaustHoodButtonClass* button);
	void disableLongPressTimer(ExhaustHoodButtonClass* button);
	void setButtonPresed(ExhaustHoodButtonClass* button);
	void clearButtonPresed(ExhaustHoodButtonClass* button);	
	void setButtonLongPressPresed(ExhaustHoodButtonClass* button);
	void clearButtonLongPressPresed(ExhaustHoodButtonClass* button);	
}

public class ExhaustHoodButtonClass
{
	public:
	
	// FSM feasible statuses.
	enum ButtonState
	{
		released,
		pressedValidationPending,
		pressed,
		longPressPressed,
		releasedValidationPending,
		longPressReleasedValidationPending,
	};
	
	// FSM input signals.
	uint8_t buttonInputPin;
	boolean buttonInputPinLogicLevel;
	uint32_t buttonDebounceTimeoutValue;
	uint32_t buttonLongPressTimeoutValue;
	// FSM input/output signals.
	boolean buttonDebounceTimerEnabled;
	boolean buttonLongPressTimerEnabled;
	// FSM output signals.
	boolean buttonPressedFlag;	
	boolean longPressButtonPressedFlag;
	// FSM status.
	ButtonState buttonState;
}

#endif