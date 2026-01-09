#ifndef LATCHINGRELAYDRIVER_H
#define LATCHINGRELAYDRIVER_H

// This driver is intended to control general lightning mains-powered laching relay driver using pulses.

#include <Arduino.h>

class LatchingRelayClass
{
	public:
	
	LatchingRelayClass(const uint8_t CONTROL_PIN, const boolean IS_ACTIVE_HIGH, const uint32_t PULSE_DURATION_MS);
							      
	void sendPulse(void);
	void run(void);
	void abortPulse(void);
	
	private:
	
	uint8_t controlPin;
	boolean pinLogicLevel;
	uint32_t pulseDurationMs;	
	uint32_t pulseEndInstant;
	boolean isPulseRunning;
};

#endif