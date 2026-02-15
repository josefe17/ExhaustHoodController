#include "ExhaustHoodControllerFSM.h"

void ExhaustHoodControllerFSMClass::processLightLongPress(void)
{
    if (hoodButtons.isLightButtonLongPressPressed())
    {
        if (hoodLight.isLightOn()) //If light is on
        {            
            if (isUndercabinetsLightningControlOn) // If lightning linkage is on
            {
                if (undercabinetsLightningInput.isLightOff()) // If undercabinets lighning are off
                {
                    undercabinetsLightningSwitch.sendPulse(); // Pulse them on
                    undercabinetsLighningNextExpectedStatus = 1; // Wait for this change on input line and do not actuate if so appears
                    // TODO add timeout
                }
                else // If undercabinets lighning are on
                {
                    undercabinetsLightningSwitch.sendPulse(); // Pulse them off
                    undercabinetsLighningNextExpectedStatus = 0; // Wait for this change on input line and do not actuate if so appears
                    // TODO add timeout
                    hoodLight.turnOff(); // Turn hood light off
                }
            }
            else // If linkage is off
            {
                hoodLight.turnOff(); // Turn hood light off
            }
        }
        else //If light is off
        {            
            if (isUndercabinetsLightningControlOn) // If lightning linkage is on
            {
                if (undercabinetsLightningInput.isLightOn()) // If undercabinets lighning are on
                {
                    undercabinetsLightningSwitch.sendPulse(); // Pulse them off
                    undercabinetsLighningNextExpectedStatus = 0; // Wait for this change on input line and do not actuate if so appears
                    // TODO add timeout
                }
                else // If undercabinets lighning are off
                {
                    undercabinetsLightningSwitch.sendPulse(); // Pulse them on
                    undercabinetsLighningNextExpectedStatus = 1; // Wait for this change on input line and do not actuate if so appears
                    // TODO add timeout
                    hoodLight.turnOn(); // Turn hood light on
                }
            }
            else // If linkage is off
            {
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
            hoodLight.turnOff(); // Turn hood light off            
        }
        else //If light is off
        {
            hoodLight.turnOn(); // Turn hood light on
        }        
    }           
}