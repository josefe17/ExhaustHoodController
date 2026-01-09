#ifndef BUTTONCONTROLPANEL_H
#define BUTTONCONTROLPANEL_H

// This module processes the exhaust hood physical keyboard.

#include <Arduino.h>
#include "Debouncedbutton.h"

class ButtonControlPanelClass
{
	public:
	
	const uint32_t BUTTON_CYCLE_TIME_MS = 20;
	const uint16_t BUTTON_DEBOUNCE_CYCLE_COUNTS = 2; // Times BUTTON_CYCLE_TIME_MS = 60 ms
    const uint16_t NUMBER_OF_CYCLES_TO_START_MONITORING_MULTIPLE_BUTTONS_PRESSED = 1; // Add to debounce cycles since the fist electrical pulse takes event.
    const uint16_t MINIMUM_COUNT_FOR_SHORT_PRESS = 4;
    const uint16_t MAXIMUM_COUNT_FOR_SHORT_PRESS = 30;  
    const uint16_t MINIMUM_COUNT_FOR_LONG_PRESS = 50;
	
	ButtonControlPanelClass(const uint8_t FIRST_SPEED_BUTTON_PIN, const boolean IS_FIRST_SPEED_BUTTON_ACTIVE_HIGH, const boolean FIRST_SPEED_BUTTON_INTERNAL_PULLUP_ENABLE,
							const uint8_t SECOND_SPEED_BUTTON_PIN, const boolean IS_SECOND_SPEED_BUTTON_ACTIVE_HIGH, const boolean SECOND_SPEED_BUTTON_INTERNAL_PULLUP_ENABLE,
							const uint8_t THIRD_SPEED_BUTTON_PIN, const boolean IS_THIRD_SPEED_BUTTON_ACTIVE_HIGH, const boolean THIRD_SPEED_BUTTON_INTERNAL_PULLUP_ENABLE,
							const uint8_t LIGHT_BUTTON_PIN, const boolean IS_LIGHT_BUTTON_ACTIVE_HIGH, const boolean LIGHT_BUTTON_INTERNAL_PULLUP_ENABLE);
  						
    boolean areAllButtonsReleasedPressed(void);
                        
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
	
	// This is private beacuse is physically set (there are 4 buttons only), thus it cannot be changed.
	static const uint8_t NUMBER_OF_BUTTONS = 4; // LIGHT, 1ST SPEED/ON-OFF, 2ND SPEED, 3RD SPEED
	DebouncedButtonClass FirstSpeedButton, SecondSpeedButton, ThirdSpeedButton, LightButton;
    
    // The button control panel status.
    ControlPanelStatus controlPanelStatus;
	
	// Block new button events until all the buttons are released.
    boolean releasePending;	
    
};

#endif