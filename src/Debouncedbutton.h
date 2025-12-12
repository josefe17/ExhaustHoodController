#ifndef DEBOUNCEDBUTTON_H
#define DEBOUNCEDBUTTON_H

// This module reads and debouces mechanical buttons distinguising
// between short and long presses.

#include <Arduino.h>

class DebouncedButtonClass
{
	public:
	
    //  Default constructor
    //  Required due to the array in ButtonControlPanel
    DebouncedButtonClass();
    
	DebouncedButtonClass(const uint8_t BUTTON_PIN, const boolean IS_BUTTON_ACTIVE_HIGH, const boolean BUTTON_INTERNAL_PULLUP_ENABLE,
						 const uint32_t BUTTON_CYCLE_TIME_MS, const uint16_t BUTTON_DEBOUNCE_CYCLE_COUNTS);
	
	void FSMInit(void);
	void FSMrun(void);
	
	uint16_t getButtonCurrentPulseCounts(void);
	uint16_t getButtonLastPulseCounts(void);
	private:
	
	// FSM feasible statuses.
	enum ButtonState
	{
		released,
		pressedValidationPending,
		pressed,		
	    releasedValidationPending
	};
	
			
	// FSM input signals.
	uint32_t buttonCycleTime;
    uint32_t buttonCycleTimeCounter;
	uint8_t buttonInputPin;
	boolean buttonInputPinLogicLevel;
	uint16_t buttonDebounceCycleCounts;
	boolean buttonDebounceTimerEnabled;
    uint16_t buttonDebounceCycleCounter;
	// FSM output signals.
    uint16_t buttonCurrentCycleCount;
    uint16_t buttonLastCycleCount;
	// FSM status.
	ButtonState buttonState;
	
	// FSM input signals handling.
	boolean isPinLineAsserted(void);    
	boolean isDebounceTimeoutOver(void);
    
	// FSM output signals handling.
	void enableDebounceTimer(void);
	void disableDebounceTimer(void);    
    void clearCurrentPulseCounts(void);
    void incrementCurrentPulseCounts(void);

	// Button debounce sub-FSM handling.
    void runDebounceTimer(void);
    
    // Counter latch sub-FSM handling
    void copyCurrentToLastPulseCounts(void);
    
    // FSM clock functions    
    boolean checkFSMClockTimeoutAndReload();    
};

#endif