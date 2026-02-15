#include "ExhaustHoodControllerFSM.h"

void ExhaustHoodControllerFSMClass::processLightLongPress(void)
{
    if (hoodButtons.isLightButtonLongPressPressed())
    {
        if (hoodLight.isLightOn()) //If light is on
        {            
            if (isExternalLightningControlOn) // If lightning linkage is on
            {
                if (undercabinetsLightningInput.isLightOff()) // If undercabinets lighning are off
                {
                    undercabinetsLightningSwitch.sendPulse(); // Pulse them on
                    undercabinetsLighningNextExpectedStatus = 1; // Wait for this change on input line and do not actuate if so appears
                    // TODO add timeout
                    // During this period, disable actuating the hood light from that event, as it is a feedback
                    // If pulse was successful, set the proper external lightning events
                    lastExternalLightningEvent = ExhaustHoodControllerFSMClass::ExternalLightningTurnedOnByPanel;
                    lastExternalLightningPanelEvent = ExhaustHoodControllerFSMClass::ExternalLightningTurnedOnByPanel;
                }
                else // If undercabinets lighning are on
                {
                    undercabinetsLightningSwitch.sendPulse(); // Pulse them off
                    undercabinetsLighningNextExpectedStatus = 0; // Wait for this change on input line and do not actuate if so appears
                    // TODO add timeout
                    // During this period, disable actuating the hood light from that event, as it is a feedback
                    // If pulse was successful, set the proper external lightning events
                    lastExternalLightningEvent = ExhaustHoodControllerFSMClass::ExternalLightningTurnedOffByPanel;
                    lastExternalLightningPanelEvent = ExhaustHoodControllerFSMClass::ExternalLightningTurnedOffByPanel;
                    // Turn hood light off
                    lastHoodLightEvent = ExhaustHoodControllerFSMClass::HoodLightTurnedOffByPanel;
                    lastHoodLightPanelEvent = ExhaustHoodControllerFSMClass::HoodLightTurnedOffByPanel;
                    hoodLight.turnOff();
                }
            }
            else // If linkage is off
            {
                lastHoodLightEvent = ExhaustHoodControllerFSMClass::HoodLightTurnedOffByPanel;
                lastHoodLightPanelEvent = ExhaustHoodControllerFSMClass::HoodLightTurnedOffByPanel;
                hoodLight.turnOff(); // Turn hood light off
            }
        }
        else //If light is off
        {            
            if (isExternalLightningControlOn) // If lightning linkage is on
            {
                if (undercabinetsLightningInput.isLightOn()) // If undercabinets lighning are on
                {
                    undercabinetsLightningSwitch.sendPulse(); // Pulse them off
                    undercabinetsLighningNextExpectedStatus = 0; // Wait for this change on input line and do not actuate if so appears
                    // TODO add timeout
                    // During this period, disable actuating the hood light from that event, as it is a feedback
                    // If pulse was successful, set the proper external lightning events    
                    lastExternalLightningEvent = ExhaustHoodControllerFSMClass::ExternalLightningTurnedOffByPanel;
                    lastExternalLightningPanelEvent = ExhaustHoodControllerFSMClass::ExternalLightningTurnedOffByPanel;
                }
                else // If undercabinets lighning are off
                {
                    undercabinetsLightningSwitch.sendPulse(); // Pulse them on
                    undercabinetsLighningNextExpectedStatus = 1; // Wait for this change on input line and do not actuate if so appears
                    // TODO add timeout
                    // During this period, disable actuating the hood light from that event, as it is a feedback
                    // If pulse was successful, set the proper external lightning events
                    lastExternalLightningEvent = ExhaustHoodControllerFSMClass::ExternalLightningTurnedOnByPanel;
                    lastExternalLightningPanelEvent = ExhaustHoodControllerFSMClass::ExternalLightningTurnedOnByPanel;                    
                    // Turn hood light on
                    lastHoodLightEvent = ExhaustHoodControllerFSMClass::HoodLightTurnedOnByPanel;
                    lastHoodLightPanelEvent = ExhaustHoodControllerFSMClass::HoodLightTurnedOnByPanel;
                    hoodLight.turnOn();
                }
            }
            else // If linkage is off
            {
                lastHoodLightEvent = ExhaustHoodControllerFSMClass::HoodLightTurnedOnByPanel;
                lastHoodLightPanelEvent = ExhaustHoodControllerFSMClass::HoodLightTurnedOnByPanel;
                hoodLight.turnOn(); // Turn hood light on
            }
        } 
    }           
}

void ExhaustHoodControllerFSMClass::processLightShortPress(void)
{
    if (hoodButtons.isLightButtonPressed())
    {
        if (hoodLight.isLightOn()) //If light is on
        {    
            lastHoodLightEvent = ExhaustHoodControllerFSMClass::HoodLightTurnedOffByPanel;
            lastHoodLightPanelEvent = ExhaustHoodControllerFSMClass::HoodLightTurnedOffByPanel;        
            hoodLight.turnOff(); // Turn hood light off            
        }
        else //If light is off
        {
            lastHoodLightEvent = ExhaustHoodControllerFSMClass::HoodLightTurnedOnByPanel;
            lastHoodLightPanelEvent = ExhaustHoodControllerFSMClass::HoodLightTurnedOnByPanel;          
            hoodLight.turnOn(); // Turn hood light on
        }        
    }           
}

void ExhaustHoodControllerFSMClass::processExhaustSystemPowerButtonShortPress(void)
{
  if (hoodButtons.isFirstSpeedButtonPressed()) // Toggle exhaust power
  {
    if (hoodFanMotor.getSpeed() == 0)
    {
      switch (lastExhaustSystemSpeedChangeByPanelValueEvent)
      {
        default:
        case ExhaustHoodControllerFSMClass::ExhaustSetSpeedToOneByPanel:
          lastExhaustSystemEvent = ExhaustHoodControllerFSMClass::ExhaustSetSpeedToOneByPanel;
          lastExhaustSystemPanelEvent = ExhaustHoodControllerFSMClass::ExhaustSetSpeedToOneByPanel;
          lastExhaustSystemPowerEvent = ExhaustHoodControllerFSMClass::ExhaustTurnedOnByPanel;
          lastExhaustSystemSpeedChangeDirectionEvent = ExhaustHoodControllerFSMClass::ExhaustSpeedStayByPanel;
          lastExhaustSystemSpeedChangeValueEvent = ExhaustHoodControllerFSMClass::ExhaustSetSpeedToOneByPanel;
          lastExhaustSystemSpeedChangeByPanelValueEvent = ExhaustHoodControllerFSMClass::ExhaustSetSpeedToOneByPanel;
          hoodFanMotor.setFirstSpeed();
          break;
        case ExhaustHoodControllerFSMClass::ExhaustSetSpeedToTwoByPanel:
          lastExhaustSystemEvent = ExhaustHoodControllerFSMClass::ExhaustSetSpeedToTwoByPanel;
          lastExhaustSystemPanelEvent = ExhaustHoodControllerFSMClass::ExhaustSetSpeedToTwoByPanel;
          lastExhaustSystemPowerEvent = ExhaustHoodControllerFSMClass::ExhaustTurnedOnByPanel;
          lastExhaustSystemSpeedChangeDirectionEvent = ExhaustHoodControllerFSMClass::ExhaustSpeedStayByPanel;
          lastExhaustSystemSpeedChangeValueEvent = ExhaustHoodControllerFSMClass::ExhaustSetSpeedToTwoByPanel;
          lastExhaustSystemSpeedChangeByPanelValueEvent = ExhaustHoodControllerFSMClass::ExhaustSetSpeedToTwoByPanel;
          hoodFanMotor.setSecondSpeed();
          break;
        case ExhaustHoodControllerFSMClass::ExhaustSetSpeedToThreeByPanel:
          lastExhaustSystemEvent = ExhaustHoodControllerFSMClass::ExhaustSetSpeedToThreeByPanel;
          lastExhaustSystemPanelEvent = ExhaustHoodControllerFSMClass::ExhaustSetSpeedToThreeByPanel;
          lastExhaustSystemPowerEvent = ExhaustHoodControllerFSMClass::ExhaustTurnedOnByPanel;
          lastExhaustSystemSpeedChangeDirectionEvent = ExhaustHoodControllerFSMClass::ExhaustSpeedStayByPanel;
          lastExhaustSystemSpeedChangeValueEvent = ExhaustHoodControllerFSMClass::ExhaustSetSpeedToThreeByPanel;
          lastExhaustSystemSpeedChangeByPanelValueEvent = ExhaustHoodControllerFSMClass::ExhaustSetSpeedToThreeByPanel;
          hoodFanMotor.setThirdSpeed();
          break;
      }
    }
    else
    {      
      lastExhaustSystemEvent = ExhaustHoodControllerFSMClass::ExhaustTurnedOffByPanel;
      lastExhaustSystemPanelEvent = ExhaustHoodControllerFSMClass::ExhaustTurnedOffByPanel;
      lastExhaustSystemPowerEvent = ExhaustHoodControllerFSMClass::ExhaustTurnedOffByPanel;
      hoodFanMotor.turnOff();
    }
  }
}


void ExhaustHoodControllerFSMClass::processExhaustSystemSecondSpeedButtonShortPress(void)
{
  if (hoodButtons.isSecondSpeedButtonPressed()) // // Decrease speed
{
    switch (hoodFanMotor.getSpeed())
    {
      case 3:
        lastExhaustSystemEvent = ExhaustHoodControllerFSMClass::ExhaustSpeedDecreasedByPanel;
        lastExhaustSystemPanelEvent = ExhaustHoodControllerFSMClass::ExhaustSpeedDecreasedByPanel;
        lastExhaustSystemSpeedChangeDirectionEvent = ExhaustHoodControllerFSMClass::ExhaustSpeedDecreasedByPanel;
        lastExhaustSystemSpeedChangeValueEvent = ExhaustHoodControllerFSMClass::ExhaustSetSpeedToTwoByPanel;
        lastExhaustSystemSpeedChangeByPanelValueEvent = ExhaustHoodControllerFSMClass::ExhaustSetSpeedToTwoByPanel;
        hoodFanMotor.setSecondSpeed();
        break;
      case 2:
        lastExhaustSystemEvent = ExhaustHoodControllerFSMClass::ExhaustSpeedDecreasedByPanel;
        lastExhaustSystemPanelEvent = ExhaustHoodControllerFSMClass::ExhaustSpeedDecreasedByPanel;
        lastExhaustSystemSpeedChangeDirectionEvent = ExhaustHoodControllerFSMClass::ExhaustSpeedDecreasedByPanel;
        lastExhaustSystemSpeedChangeValueEvent = ExhaustHoodControllerFSMClass::ExhaustSetSpeedToOneByPanel;
        lastExhaustSystemSpeedChangeByPanelValueEvent = ExhaustHoodControllerFSMClass::ExhaustSetSpeedToOneByPanel;
        hoodFanMotor.setFirstSpeed();
        break;
      default:
        break;
    }
  }
}

void ExhaustHoodControllerFSMClass::processExhaustSystemThirdSpeedButtonShortPress(void)
{
  if (hoodButtons.isThirdSpeedButtonPressed()) // // Increase speed
{
    switch (hoodFanMotor.getSpeed())
    {
      case 1:
        lastExhaustSystemEvent = ExhaustHoodControllerFSMClass::ExhaustSpeedIncreasedByPanel;
        lastExhaustSystemPanelEvent = ExhaustHoodControllerFSMClass::ExhaustSpeedIncreasedByPanel;
        lastExhaustSystemSpeedChangeDirectionEvent = ExhaustHoodControllerFSMClass::ExhaustSpeedIncreasedByPanel;
        lastExhaustSystemSpeedChangeValueEvent = ExhaustHoodControllerFSMClass::ExhaustSetSpeedToTwoByPanel;
        lastExhaustSystemSpeedChangeByPanelValueEvent = ExhaustHoodControllerFSMClass::ExhaustSetSpeedToTwoByPanel;
        hoodFanMotor.setSecondSpeed();
        break;
      case 2:
        lastExhaustSystemEvent = ExhaustHoodControllerFSMClass::ExhaustSpeedIncreasedByPanel;
        lastExhaustSystemPanelEvent = ExhaustHoodControllerFSMClass::ExhaustSpeedIncreasedByPanel;
        lastExhaustSystemSpeedChangeDirectionEvent = ExhaustHoodControllerFSMClass::ExhaustSpeedIncreasedByPanel;
        lastExhaustSystemSpeedChangeValueEvent = ExhaustHoodControllerFSMClass::ExhaustSetSpeedToThreeByPanel;
        lastExhaustSystemSpeedChangeByPanelValueEvent = ExhaustHoodControllerFSMClass::ExhaustSetSpeedToThreeByPanel;
        hoodFanMotor.setThirdSpeed();
        break;
      default:
        break;
    }
  }
}

void ExhaustHoodControllerFSMClass::processSettings(void)
{
  // Fan and light shall be both off to change any setting
  if (hoodFanMotor.getSpeed() != 0 ||  hoodLight.isLightOn())
  {
    return;
  }
  // Hood light settings
  // Off + light: hood light not controllable by hob
  if (hoodButtons.areFirstSpeedAndLightButtonsLongPressPressed())
  {
    isHoodLightSwitchableOnByHob = false;
    isHoodLightSwitchableOffByHob = false;
    // TODO
    // Mark to persist
    return;
  }
  // Off + light + 2nd: hood light only switchable off by hob
  if (hoodButtons.areFirstSecondSpeedsAndLightButtonsLongPressPressed())
  {
    isHoodLightSwitchableOnByHob = false;
    isHoodLightSwitchableOffByHob = true;
    // TODO
    // Mark to persist
    return;
  }
  // Off + light + 3rd: hood light full switchable by hob
  if (hoodButtons.areFirstThirdSpeedsAndLightButtonsLongPressPressed())
  {
    isHoodLightSwitchableOnByHob = true;
    isHoodLightSwitchableOffByHob = true;
    // TODO
    // Mark to persist
    return;
  } 
  // External lightning settings
  // Light + 2nd: toggle on/off external lightning control by hood light long press
  if (hoodButtons.areSecondSpeedAndLightButtonsLongPressPressed())
  {
    if (isExternalLightningControlOn)
    {
      isExternalLightningControlOn = false;
    }
    else
    {
      isExternalLightningControlOn = true;
    }
    // TODO
    // Mark to persist
    return;
  }
  // Light + 3rd: toggle on/off hood light control by external lightning input
  if (hoodButtons.areThirdSpeedAndLightButtonsLongPressPressed())
  {
    if (isHoodLightExternalControlOn)
    {
      isHoodLightExternalControlOn = false;
    }
    else
    {
      isHoodLightExternalControlOn = true;
    }
    // TODO
    // Mark to persist
    return;
  }
  if (hoodButtons.areFirstAndSecondSpeedsButtonsLongPressPressed())
  {
    if (isHoodSpeedControllableByHob)
    {
      isHoodSpeedControllableByHob = false;
    }
    else
    {
      isHoodSpeedControllableByHob = true;
    }
    // TODO
    // Mark to persist
    return;
  }
  if (hoodButtons.areFirstSecondAndThirdSpeedsButtonsLongPressPressed())
  {
    if (isHoodSpeedControllableByHob)
    {
      isHoodSpeedControllableByHob = false;
    }
    else
    {
      isHoodSpeedControllableByHob = true;
    }
    // TODO
    // Mark to persist
    return;
  }
  if (hoodButtons.areFirstSecondThirdSpeedsAndLightButtonsLongPressPressed())
  {
    if (isHoodExhaustSystemOnlySwitchableOffByHobWithLightOffCommand)
    {
      isHoodExhaustSystemOnlySwitchableOffByHobWithLightOffCommand = false;
    }
    else
    {
      isHoodExhaustSystemOnlySwitchableOffByHobWithLightOffCommand = true;
    }
    // TODO
    // Mark to persist
    return;
  }
} 
  