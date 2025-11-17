#include "ACPowerFailDetectionDriver.h"
#include <EEPROM.h>

ACPowerFailDetectionClass::ACPowerFailDetectionClass(const uint8_t INPUT_PIN, const boolean IS_DETECTION_FALLING_EDGE_TRIGGERED, const boolean IS_INTERNAL_PULLUP_ENABLED,
													 volatile void* const POINTER_TO_DATA_TO_PERSIST_ON_POWER_FAIL, const int16_t STORE_ADDRESS)
{
	pointerToDataToPersist = POINTER_TO_DATA_TO_PERSIST_ON_POWER_FAIL;
	storeAddress = STORE_ADDRESS;	
	if (IS_INTERNAL_PULLUP_ENABLED)
	{	
		pinMode(INPUT_PIN, INPUT_PULLUP);
	}
	else
	{
		pinMode(INPUT_PIN, INPUT);
	}	
	isACFailDetectionInterruptFallingEdgeTriggered = IS_DETECTION_FALLING_EDGE_TRIGGERED; 	
}

void ACPowerFailDetectionClass::beginMonitoringACPower(void)
{
	if (isACFailDetectionInterruptFallingEdgeTriggered)
	{
		attachInterrupt(digitalPinToInterrupt(INPUT_PIN), persistDataCallback, FALLING);
	}
	else
	{
		attachInterrupt(digitalPinToInterrupt(INPUT_PIN), persistDataCallback, RISING);
	}	
}

void ACPowerFailDetectionClass::retrieveDataFromEEPROM(void)
{
	EEPROM.get(storeAddress, *pointerToDataToPersist);
}

void ACPowerFailDetectionClass::persistDataCallback(void)
{
	EEPROM.put(storeAddress, *pointerToDataToPersist);
}
	