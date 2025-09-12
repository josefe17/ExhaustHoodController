#ifndef BUTTONCONTROLPANEL_H
#define BUTTONCONTROLPANEL_H

// This module processes the exhaust hood physical keyboard.

#include <Arduino.h>
#include "DebouncedButton.h"

class ButtonControlPanelClass
{
	public:	
	
	const uint32_t BUTTON_DEBOUNCE_TIME_MS = 250;
	const uint32_t BUTTON_LONG_PRESS_TIME_MS = 800;
	
	ButtonControlPanelClass(const uint8_t FIRST_SPEED_BUTTON_PIN, const boolean IS_FIRST_SPEED_BUTTON_ACTIVE_HIGH, const boolean FIRST_SPEED_BUTTON_INTERNAL_PULLUP_ENABLE,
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
	
	// This is private beacuse is physically set (there are 4 buttons only), thus it cannot be changed.
	const uint8_t NUMBER_OF_BUTTONS = 4; // LIGHT, 1ST SPEED/ON-OFF, 2ND SPEED, 3RD SPEED
	DebouncedButtonClass[NUMBER_OF_BUTTONS] buttonBuffer;
	
	// Buffers for synchronizating all events (for dual and triple press)	
	boolean firstSpeedButtonPressedBuffer;
	boolean secondSpeedButtonPressedBuffer;
	boolean thirdSpeedButtonPressedBuffer;
	boolean lightButtonPressedBuffer;
	
	boolean firstSpeedButtonLongPressPressedBuffer;
	boolean secondSpeedButtonLongPressPressedBuffer;
	boolean thirdSpeedButtonLongPressPressedBuffer;
	boolean lightButtonLongPressPressedBuffer;	
	
	// Latch for disabling return values until all buttons actions are sync.
	
	boolean voidButtonActionsReleases;
	
	boolean isFirstSpeedButtonHeld(void);
	boolean isSecondSpeedButtonHeld(void);
	boolean isThirdSpeedButtonHeld(void);
	boolean isLightButtonHeld(void);			
}

#endif