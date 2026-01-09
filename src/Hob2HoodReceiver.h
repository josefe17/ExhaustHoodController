#ifndef HOB2HOODRECEIVER_H
#define HOB2HOODRECEIVER_H

// This module processes the received infrarred commands and generates
// the signals to indicate the requried switching actions.

#include <Arduino.h>

class Hob2HoodReceiverClass
{
	public:
	
	Hob2HoodReceiverClass(const uint8_t INFRARED_PIN);

	void run(void);
		
	int8_t getLastReceivedFanMotorSpeed(void);
	
	int8_t getLastReceivedLightStatus(void);

	private:

	static const uint32_t HOB_2_HOOD_HASH_CODE_FAN_1 = 0xE3C01BE2;
	static const uint32_t HOB_2_HOOD_HASH_CODE_FAN_2 = 0xD051C301;
	static const uint32_t HOB_2_HOOD_HASH_CODE_FAN_3 = 0xC22FFFD7;
	static const uint32_t HOB_2_HOOD_HASH_CODE_FAN_4 = 0xB9121B29;
	static const uint32_t HOB_2_HOOD_HASH_CODE_FAN_OFF = 0x55303A3;
	static const uint32_t HOB_2_HOOD_HASH_CODE_LIGHT_ON = 0xE208293C;
	static const uint32_t HOB_2_HOOD_HASH_CODE_LIGHT_OFF = 0x24ACF947;
	
	int8_t lastSpeed;	
	int8_t lastLightStatus;	

};

#endif