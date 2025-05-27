#include "Hob2HoodReceiver.h"
#define USE_IRREMOTE_HPP_AS_PLAIN_INCLUDE // Required by IRremote library hpp things.
#define DECODE_HASH  // Required by Hob2Hood example.
#include <IRremote.hpp>

Hob2HoodReceiverClass::Hob2HoodReceiverClass(const uint8_t INFRARED_PIN)
{
	lastSpeed = -1;
	lastLightStatus = -1;
	IrReceiver.begin(INFRARED_PIN, DISABLE_LED_FEEDBACK);
}

void Hob2HoodReceiverClass::run(void)
{
	if (IrReceiver.decode())
	{
		IrReceiver.resume();
		switch (IrReceiver.decodedIRData.decodedRawData) 
		{
			case HOB_2_HOOD_HASH_CODE_FAN_OFF:
				lastSpeed = 0;
				break;
			case HOB_2_HOOD_HASH_CODE_FAN_1:
				lastSpeed = 1;
				break;
			case HOB_2_HOOD_HASH_CODE_FAN_2:
				lastSpeed = 2;
				break;
			case HOB_2_HOOD_HASH_CODE_FAN_3:
				lastSpeed = 3;
				break;
			case HOB_2_HOOD_HASH_CODE_FAN_4:
				lastSpeed = 4;
				break;
			case HOB_2_HOOD_HASH_CODE_LIGHT_ON:
				lastLightStatus = 1;
				break;
			case HOB_2_HOOD_HASH_CODE_LIGHT_OFF:
				lastLightStatus = 0;
				break;
			default:
				lastSpeed = 0;
				lastLightStatus = 0;
				break;
		}
    }
}

int8_t Hob2HoodReceiverClass::getLastReceivedFanMotorSpeed(void)
{
		int8_t temporaryVariable = lastSpeed;
		lastSpeed = -1;
		return temporaryVariable;
}	

int8_t Hob2HoodReceiverClass::getLastReceivedLightStatus(void)
{
		int8_t temporaryVariable = lastLightStatus;
		lastLightStatus = -1;
		return temporaryVariable;
}