#ifndef BUTTONCONTROLPANEL_H
#define BUTTONCONTROLPANEL_H

// This module processes the exhaust hood physical keyboard.

#include <Arduino.h>
#include "DebouncedButton.h"

class ButtonControlPanelClass
{
	public:	
	
	const uint32_t BUTTON_CYCLE_TIME_MS = 20;
	const uint16_t BUTTON_DEBOUNCE_CYCLE_COUNTS = 3; // Times BUTTON_CYCLE_TIME_MS = 60 ms
    const uint16_t NUMBER_OF_CYCLES_TO_START_MONITORING_MULTIPLE_BUTTONS_PRESSED = 1; // Add to debounce cycles since the fist electrical pulse takes event.
	
	ButtonControlPanelClass(const uint8_t FIRST_SPEED_BUTTON_PIN, const boolean IS_FIRST_SPEED_BUTTON_ACTIVE_HIGH, const boolean FIRST_SPEED_BUTTON_INTERNAL_PULLUP_ENABLE,
							const uint8_t SECOND_SPEED_BUTTON_PIN, const boolean IS_SECOND_SPEED_BUTTON_ACTIVE_HIGH, const boolean SECOND_SPEED_BUTTON_INTERNAL_PULLUP_ENABLE,
							const uint8_t THIRD_SPEED_BUTTON_PIN, const boolean IS_THIRD_SPEED_BUTTON_ACTIVE_HIGH, const boolean THIRD_SPEED_BUTTON_INTERNAL_PULLUP_ENABLE,
							const uint8_t LIGHT_BUTTON_PIN, const boolean IS_LIGHT_BUTTON_ACTIVE_HIGH, const boolean LIGHT_BUTTON_INTERNAL_PULLUP_ENABLE);
                            
    enum ControlPanelStatus
    {
        Unavailable,
        AllButtonsReleased,
        FirstSpeedButtonPressed,
        FirstSpeedButtonLongPressPressed,
        SecondSpeedButtonPressed,
        SecondSpeedButtonLongPressPressed,
        ThirdSpeedButtonPressed,
        ThirdSpeedButtonLongPressPressed,                    
        LightButtonPressed,
        LightButtonLongPressPressed,
        FirstAndSecondSpeedsButtonsLongPressPressed,
        FirstAndThirdSpeedsButtonsLongPressPressed,
        SecondAndThirdSpeedsButtonsLongPressPressed,
        FirstSecondAndThirdSpeedsButtonsLongPressPressed,
        FirstSpeedAndLightButtonsLongPressPressed,
        SecondSpeedAndLightButtonsLongPressPressed,
        ThirdSpeedAndLightButtonsLongPressPressed,
        FirstSecondSpeedsAndLightButtonsLongPressPressed,
        FirstThirdSpeedsAndLightButtonsLongPressPressed,
        SecondThirdSpeedsAndLightButtonsLongPressPressed,
        FirstSecondThirdSpeedsAndLightButtonsLongPressPressed
    };
    
    							
    boolean areAllButtonsReleased(void);	
    
	boolean isFirstSpeedButtonPressed(void);
	boolean isSecondSpeedButtonPressed(void);
	boolean isThirdSpeedButtonPressed(void);
	boolean isLightButtonPressed(void);
	
	boolean isFirstSpeedButtonLongPressPressed(void);
	boolean isSecondSpeedButtonLongPressPressed(void);
	boolean isThirdSpeedButtonLongPressPressed(void);
	boolean isLightButtonLongPressPressed(void);
    
    boolean areFirstAndSecondSpeedsButtonsLongPressPressed(void);
    boolean areFirstAndThirdSpeedsButtonsLongPressPressed(void);
    boolean areSecondAndThirdSpeedsButtonsLongPressPressed(void);
    boolean areFirstSecondAndThirdSpeedsButtonsLongPressPressed(void);
    boolean areFirstSpeedAndLightButtonsLongPressPressed(void);
    boolean areSecondSpeedAndLightButtonsLongPressPressed(void);
    boolean areThirdSpeedAndLightButtonsLongPressPressed(void);
    boolean areFirstSecondSpeedsAndLightButtonsLongPressPressed(void);
    boolean areFirstThirdSpeedsAndLightButtonsLongPressPressed(void);
    boolean areSecondThirdSpeedsAndLightButtonsLongPressPressed(void);
    boolean areFirstSecondThirdSpeedsAndLightButtonsLongPressPressed(void);
	
	void FSMInit(void);
	void FSMRun(void);
	
	private:
	
	// This is private beacuse is physically set (there are 4 buttons only), thus it cannot be changed.
	const uint8_t NUMBER_OF_BUTTONS = 4; // LIGHT, 1ST SPEED/ON-OFF, 2ND SPEED, 3RD SPEED
	DebouncedButtonClass[NUMBER_OF_BUTTONS] buttonBuffer;
    
    ControlPanelStatus controlPanelStatus;
	
	// Buffers for synchronizating all events (for dual and triple press)

    boolean voidButtonActionsReleases;	
    
	boolean firstSpeedButtonPressedBuffer;
	boolean secondSpeedButtonPressedBuffer;
	boolean thirdSpeedButtonPressedBuffer;
	boolean lightButtonPressedBuffer;
	
	boolean firstSpeedButtonLongPressPressedBuffer;
	boolean secondSpeedButtonLongPressPressedBuffer;
	boolean thirdSpeedButtonLongPressPressedBuffer;
	boolean lightButtonLongPressPressedBuffer;

    boolean checkingForMultipleButtonPresses;
    boolean firstSpeedButtonMultipleModeEnabled;
    boolean secondSpeedButtonMultipleModeEnabled;
    boolean thirdSpeedButtonMultipleModeEnabled;
    boolean lightButtonMultipleModeEnabled;
    
    boolean areAllButtonsReleased(void);
    boolean isFirstSpeedButtonPressedAlone(void);
    boolean isSecondSpeedButtonPressedAlone(void);
    boolean isThirdSpeedButtonPressedAlone(void);
    boolean isLightButtonPressedAlone(void);
    
    boolean isFirstSpeedButtonShortPressAsserted(void);
	boolean isSecondSpeedButtonShortPressAsserted(void);
	boolean isThirdSpeedButtonShortPressAsserted(void);
	boolean isLightButtonShortPressAsserted(void);
    
    boolean isFirstSpeedButtonLongPressAsserted(void);
	boolean isSecondSpeedButtonLongPressAsserted(void);
	boolean isThirdSpeedButtonLongPressAsserted(void);
	boolean isLightButtonLongPressAsserted(void);
    
    boolean isFirstSpeedButtonMultiplePulsationsStatusValid(void);
    boolean isSecondSpeedButtonMultiplePulsationsStatusValid(void);
    boolean isThirdSpeedButtonMultiplePulsationsStatusValid(void);
    boolean isLightButtonMultiplePulsationsStatusValid(void);    
}

#endif