#ifndef EXHAUSTHOODCONTROLLERFSM_H
#define EXHAUSTHOODCONTROLLERFSM_H

#include <Arduino.h>
#include "Hob2HoodReceiver.h"
#include "ButtonControlPanel.h"
#include "ExternalLightningInputDriver.h"
#include "ThreeSpeedInductionFanMotorDriver.h"
#include "LightDriver.h"
#include "LatchingRelayDriver.h"
#include "ACPowerFailDetectionDriver.h"

class ExhaustHoodControllerFSMClass
{
    public:
    
    Hob2HoodReceiverClass hobControl;
    ButtonControlPanel hoodButtons;
    ExternalLightningInputClass undercabinetsLightningInput;
    ThreeSpeedInductionMotorClass hoodFanMotor;
    LightClass hoodLight;
    LatchingRelayClass undercabinetsLightningSwitch;
    ACPowerFailDetectionClass mainsPowerDetectionInput; 
    
    ExhaustHoodControllerFSMClass();
    
    void FSMInit(void);
    void FSMRun(void);   
      
    
};

#endif