#include "LatchingRelayDriver.h"

LatchingRelayClass::LatchingRelayClass(const uint8_t CONTROL_PIN, const boolean IS_ACTIVE_HIGH, const uint32_t PULSE_DURATION_MS)
{
	controlPin = CONTROL_PIN;
	pinLogicLevel = IS_ACTIVE_HIGH;
	pulseDurationMs = PULSE_DURATION_MS;
	pinMode(controlPin, OUTPUT);
	isPulseRunning = false;
	if (pinLogicLevel)
	{
		digitalWrite(controlPin, LOW);
	}
	else
	{
		digitalWrite(controlPin, HIGH);
	}
}
	
							  
void LatchingRelayClass::sendPulse(void)
{
	if (isPulseRunning)
	{
		return;
	}
	pulseEndInstant = ((uint32_t) millis()) + pulseDurationMs;
	if (pinLogicLevel)
	{
		digitalWrite(controlPin, HIGH);
	}
	else
	{
		digitalWrite(controlPin, LOW);
	}
	isPulseRunning = true;
}
	
void LatchingRelayClass::run(void)
{
	if (isPulseRunning)
	{	
		if (millis() >= pulseEndInstant)
		{
			if (pinLogicLevel)
			{
				digitalWrite(controlPin, LOW);
			}
			else
			{
				digitalWrite(controlPin, HIGH);
			}
			isPulseRunning = false;
		}
	}
}

void LatchingRelayClass::abortPulse(void)
{
	if (isPulseRunning)
	{
		if (pinLogicLevel)
		{
			digitalWrite(controlPin, LOW);
		}
		else
		{
			digitalWrite(controlPin, HIGH);
		}
		isPulseRunning = false;		
	}
}