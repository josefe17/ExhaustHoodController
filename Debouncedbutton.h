#ifndef DEBOUNCEDBUTTON_H
#define DEBOUNCEDBUTTON_H

// This module reads and debouces mechanical buttons distinguising
// between short and long presses.

#include <Arduino.h>

public class DebouncedButtonClass
{
	public:
	
	DebouncedButtonClass(const uint8_t BUTTON_PIN, const boolean IS_BUTTON_ACTIVE_HIGH, const boolean BUTTON_INTERNAL_PULLUP_ENABLE,
						 const uint32_t BUTTON_DEBOUNCE_TIME_MS, const uint32_t BUTTON_LONG_PRESS_TIME_MS);
	
	void FSMInit(void);
	void FSMrun(void);
	
	boolean isButtonPressed(void);
	boolean isButtonLongPressPressed(void);
	boolean isButtonHeld(void);
	
	private:
	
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
	uint32_t buttonDebounceTime;
	uint32_t buttonLongPressTime;
	uint32_t buttonDebounceTimeoutInstant;
	uint32_t buttonLongPressTimeoutInstant;
	// FSM input/output signals.
	boolean buttonDebounceTimerEnabled;
	boolean buttonLongPressTimerEnabled;
	// FSM output signals.
	boolean buttonHeldFlag;
	boolean buttonPressedFlag;	
	boolean longPressButtonPressedFlag;
	// FSM status.
	ButtonState buttonState;
	
	// FSM input signals handling.
	boolean isPinLineAsserted(void);
	boolean isDebounceTimeoutOver(void);
	boolean isLongPressTimeoutOver(void);
	// FSM output signals handling.
	void enableDebounceTimer(void);
	void disableDebounceTimer(void);
	void enableLongPressTimer(void);
	void disableLongPressTimer(void);
	void setButtonHeld(void);
	void clearButtonHeld(void);
	void setButtonPresed(void);
	void clearButtonPresed(void);	
	void setButtonLongPressPresed(void);
	void clearButtonLongPressPresed(void);	
}

#endif