#include "ACPowerFailDetectionDriver.h"
#include <EEPROM.h>

ACPowerFailDetectionClass::ACPowerFailDetectionClass(const uint8_t INPUT_PIN, const boolean IS_DETECTION_FALLING_EDGE_TRIGGERED, const boolean IS_INTERNAL_PULLUP_ENABLED,
													 volatile void* const POINTER_TO_DATA_TO_PERSIST_ON_POWER_FAIL, const int16_t STORE_ADDRESS)
{
	pointerToDataToPersist = POINTER_TO_DATA_TO_PERSIST_ON_POWER_FAIL;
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
	EEPROM.get(storeAddress, (*(uint8_t*)pointerToDataToPersist));
}

void ACPowerFailDetectionClass::persistDataCallback(void)
{
	EEPROM.put(storeAddress, (*(uint8_t*)pointerToDataToPersist));
}
	