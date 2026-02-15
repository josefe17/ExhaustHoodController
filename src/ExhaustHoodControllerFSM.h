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
    ButtonControlPanelClass hoodButtons;
    ExternalLightningInputClass undercabinetsLightningInput;
    ThreeSpeedInductionMotorClass hoodFanMotor;
    LightClass hoodLight;
    LatchingRelayClass undercabinetsLightningSwitch;
    ACPowerFailDetectionClass mainsPowerDetectionInput; 
    
    ExhaustHoodControllerFSMClass();
    
    void FSMInit(void);
    void FSMRun(void);
    
    private:
    
    enum ExhaustSystemEvent
    {
      None,
      ExhaustTurnedOffByPanel,
      ExhaustTurnedOnByPanel,
      ExhaustSpeedIncreasedByPanel,
      ExhaustSpeedDecreasedByPanel,
      ExhaustSpeedStayByPanel,
      ExhaustSetSpeedToOneByPanel,
      ExhaustSetSpeedToTwoByPanel,
      ExhaustSetSpeedToThreeByPanel,
      ExhaustTurnedOffByHob,
      ExhaustTurnedOnByHob,
      ExhaustSpeedIncreasedByHob,
      ExhaustSpeedDecreasedByHob,
      ExhaustSpeedStayByHob,
      ExhaustSetSpeedToOneByHob,
      ExhaustSetSpeedToTwoByHob,
      ExhaustSetSpeedToThreeByHob,
      ExhaustSetSpeedToFourByHob,
      ExhaustTurnedOffByACPowerRestore,
      ExhaustTurnedOnByACPowerRestore,
      ExhaustSpeedIncreasedByACPowerRestore,
      ExhaustSpeedStayByACPowerRestore,
      ExhaustSpeedDecreasedByACPowerRestore,
      ExhaustSetSpeedToOneByACPowerRestore,
      ExhaustSetSpeedToTwoByACPowerRestore,
      ExhaustSetSpeedToThreeByACPowerRestore,
      ExhaustSetSpeedToFourByACPowerRestore
    };
    
    enum HoodLightEvent
    {
      None,
      HoodLightTurnedOffByPanel,
      HoodLightTurnedOnByPanel,      
      HoodLightTurnedOffByHob,
      HoodLightTurnedOnByHob,
      HoodLightTurnedOffByExternalLightningLinkage,
      HoodLightTurnedOnByExternalLightningLinkage,
      HoodLightTurnedOffByACPowerRestore,
      HoodLightTurnedOnByACPowerRestore
    };
    
    enum ExternalLightningEvent
    {
      None,
      ExternalLightningTurnedOffByPanel,
      ExternalLightningTurnedOnByPanel,      
      ExternalLightningTurnedOffByHob,
      ExternalLightningTurnedOnByHob,
      ExternalLightningTurnedOffByExternalEvent,
      ExternalLightningTurnedOnByExternalEvent,
      ExternalLightningTurnedOffByACPowerRestore,
      ExternalLightningTurnedOnByACPowerRestore
    };

  ExhaustSystemEvent lastExhaustSystemEvent, lastExhaustSystemPanelEvent, lastExhaustSystemHobEvent;
  ExhaustSystemEvent lastExhaustSystemPowerEvent, lastExhaustSystemSpeedChangeDirectionEvent, lastExhaustSystemSpeedChangeValueEvent;
  ExhaustSystemEvent lastExhaustSystemSpeedChangeByPanelValueEvent;
  
  HoodLightEvent lastHoodLightEvent, lastHoodLightPanelEvent, lastHoodLightHobEvent, lastHoodLightExternalLightningLinkageEvent;
  
  ExternalLightningEvent lastExternalLightningEvent, lastExternalLightningPanelEvent, lastExternalLightningHobEvent, lastExternalLightningExternalLightningLinkageEvent;
  
  // Enables or disables external lighning control from hood panel
  boolean isExternalLightningControlOn;
  
  // Enables or disables hood light control from external lightning input
  boolean isHoodLightExternalControlOn;
  
  // Enables or disables hood light control from hob
  boolean isHoodLightSwitchableOnByHob;
  boolean isHoodLightSwitchableOffByHob;
  
  // Enables or disabled hoob exhaust system control from hob
  boolean isHoodExhaustSystemSwitchableByHob;
  // If this is enabled, the hob cannot change hood speed, only turn it on/off.
  boolean isHoodSpeedControllableByHob;
  // If this is enabled, the hood ignores hob off command and only turns off with
  // light off command to get a delay.
  boolean isHoodExhaustSystemOnlySwitchableOffByHobWithLightOffCommand;
  
    
};

#endif