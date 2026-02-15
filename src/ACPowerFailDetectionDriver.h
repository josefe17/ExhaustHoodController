#ifndef ACPOWERFAILDETECTIONDRIVER_H
#define ACPOWERFAILDETECTIONDRIVER_H

// This driver is intended to detect changes in external lightning.

#include <Arduino.h>

class ACPowerFailDetectionClass
{
	public:
	
	ACPowerFailDetectionClass(const uint8_t INPUT_PIN, const boolean IS_DETECTION_FALLING_EDGE_TRIGGERED, const boolean IS_INTERNAL_PULLUP_ENABLED,
							  volatile void* const POINTER_TO_DATA_TO_PERSIST_ON_POWER_FAIL, const uint8_t SIZE_OF_DATA_TO_PERSIST_ON_POWER_FAIL, const int16_t STORE_ADDRESS);
							  
	void beginMonitoringACPower(void);
	
	void retrieveDataFromEEPROM(void);

	private:
    
    uint8_t inputPin;
	
	// Basically this is a physical RAM address whose content is another
	// physical RAM address whose content is the data to persist on EEPROM
	// and whose size is defined in runtime.
	static volatile void* volatile pointerToDataToPersist;
    static volatile uint8_t sizeOfDataToPersistInBytes;
	static volatile int16_t storeAddress;
	
	boolean isACFailDetectionInterruptFallingEdgeTriggered;

	static void persistDataCallback(void);
};

#endif