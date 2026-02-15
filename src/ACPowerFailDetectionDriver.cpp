#include "ACPowerFailDetectionDriver.h"
#include <EEPROM.h>

ACPowerFailDetectionClass::ACPowerFailDetectionClass(const uint8_t INPUT_PIN, const boolean IS_DETECTION_FALLING_EDGE_TRIGGERED, const boolean IS_INTERNAL_PULLUP_ENABLED,
													 volatile void* const POINTER_TO_DATA_TO_PERSIST_ON_POWER_FAIL, const uint8_t SIZE_OF_DATA_TO_PERSIST_ON_POWER_FAIL, const int16_t STORE_ADDRESS)
{
	pointerToDataToPersist = POINTER_TO_DATA_TO_PERSIST_ON_POWER_FAIL;
    sizeOfDataToPersistInBytes = SIZE_OF_DATA_TO_PERSIST_ON_POWER_FAIL;
	storeAddress = STORE_ADDRESS;	
    inputPin = INPUT_PIN;
	if (IS_INTERNAL_PULLUP_ENABLED)
	{	
		pinMode(inputPin, INPUT_PULLUP);
	}
	else
	{
		pinMode(inputPin, INPUT);
	}	
	isACFailDetectionInterruptFallingEdgeTriggered = IS_DETECTION_FALLING_EDGE_TRIGGERED; 	
}

void ACPowerFailDetectionClass::beginMonitoringACPower(void)
{
	if (isACFailDetectionInterruptFallingEdgeTriggered)
	{
		attachInterrupt(digitalPinToInterrupt(inputPin), persistDataCallback, FALLING);
	}
	else
	{
		attachInterrupt(digitalPinToInterrupt(inputPin), persistDataCallback, RISING);
	}	
}

void ACPowerFailDetectionClass::retrieveDataFromEEPROM(void)
{   
    uint8_t* pointerToDataToPersistInBytes = (uint8_t*) pointerToDataToPersist;
    uint8_t currentAddress = storeAddress;
    for (uint8_t i = 0; i < sizeOfDataToPersistInBytes; ++i)
    { 
        EEPROM.get(currentAddress, (*pointerToDataToPersistInBytes));
        ++currentAddress;
        ++pointerToDataToPersistInBytes;
    }
}

void ACPowerFailDetectionClass::persistDataCallback(void)
{
    uint8_t* pointerToDataToPersistInBytes = (uint8_t*) pointerToDataToPersist;
    uint8_t currentAddress = storeAddress;
    for (uint8_t i = 0; i < sizeOfDataToPersistInBytes; ++i)
    {        
        EEPROM.put(currentAddress++, (*pointerToDataToPersistInBytes));
        ++currentAddress;
        ++pointerToDataToPersistInBytes;
    }
}
	