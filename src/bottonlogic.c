void initProccessing()
{
    voidButtonActionsReleases = true;
    checkingForMultipleButtonPresses = false;
    firstSpeedButtonMultipleModeEnabled = false;
    secondSpeedButtonMultipleModeEnabled = false;
    thirdSpeedButtonMultipleModeEnabled = false;
    lightButtonMultipleModeEnabled = false;
    firstSpeedButtonPressedBuffer = false;
    secondSpeedButtonPressedBuffer = false;
    thirdSpeedButtonPressedBuffer = false;
    lightButtonPressedBuffer = false;
    firstSpeedButtonLongPressPressedBuffer = false;
    secondSpeedButtonLongPressPressedBuffer = false;
    thirdSpeedButtonLongPressPressedBuffer = false;
    lightButtonLongPressPressedBuffer = false;
}

void proccessPresses()
{    
    if (areAllButtonsReleased())
    {
        voidButtonActionsReleases = false;
    }
    if (!voidButtonActionsReleases)
    {
        if ((!isFirstSpeedButtonPressedAlone()) ||
            (!isSecondSpeedButtonPressedAlone()) ||
            (!isThirdSpeedButtonPressedAlone()) ||
            (!isLightButtonPressedAlone()))
        {
            checkingForMultipleButtonPresses = true;
        }
        if (isFirstSpeedButtonShortPressAsserted())
        {
            firstSpeedButtonPressedBuffer = true;
            firstSpeedButtonMultipleModeEnabled = true;
        }
        if (isFirstSpeedButtonLongPressAsserted())
        {
            firstSpeedButtonLongPressPressedBuffer = true;
            firstSpeedButtonMultipleModeEnabled = true;
        }
        if (isSecondSpeedButtonShortPressAsserted())
        {
            secondSpeedButtonPressedBuffer = true;
            secondSpeedButtonMultipleModeEnabled = true;
        }
        if (isSecondSpeedButtonLongPressAsserted())
        {
            secondSpeedButtonLongPressPressedBuffer = true;
            secondSpeedButtonMultipleModeEnabled = true;
        }
        if (isThirdSpeedButtonShortPressAsserted())
        {
            thirdSpeedButtonPressedBuffer = true;
            thirdSpeedButtonMultipleModeEnabled = true;
        }
        if (isThirdSpeedButtonLongPressAsserted())
        {
            thirdSpeedButtonLongPressPressedBuffer = true;
            thirdSpeedButtonMultipleModeEnabled = true;
        }
        if (isLightButtonShortPressAsserted())
        {
            lightButtonPressedBuffer = true;
            lightButtonMultipleModeEnabled = true;
        }
        if (isLightButtonLongPressAsserted())
        {
            lightButtonLongPressPressedBuffer = true;
            lightButtonMultipleModeEnabled = true;
        }
        if (checkingForMultipleButtonPresses)
        {
            if (isFirstSpeedButtonMultiplePulsationsStatusValid() &&
                isSecondSpeedButtonMultiplePulsationsStatusValid() &&
                isThirdSpeedButtonMultiplePulsationsStatusValid()  &&
                isLightButtonMultiplePulsationsStatusValid())
            {
                processcheckingForMultipleButtonPresses();
                checkingForMultipleButtonPresses = false;
                firstSpeedButtonMultipleModeEnabled = false;
                secondSpeedButtonMultipleModeEnabled = false;
                thirdSpeedButtonMultipleModeEnabled = false;
                lightButtonMultipleModeEnabled = false;
                voidButtonActionsReleases = true;
            }
        }
        else
        {
            processSingle();
            voidButtonActionsReleases = true;
        }
    }
}

boolean ButtonControlPanelClass::isFirstSpeedButtonPressedAlone(void)
{
    if (buttonBuffer[1].getButtonCurrentPulseCounts() >= NUMBER_OF_CYCLES_TO_START_MONITORING_MULTIPLE_BUTTONS_PRESSED && 
        (buttonBuffer[2].getButtonCurrentPulseCounts() > 0 || buttonBuffer[3].getButtonCurrentPulseCounts() > 0 || buttonBuffer[0].getButtonCurrentPulseCounts() > 0))
    {
      firstSpeedButtonMultipleModeEnabled = true;
    }
    return firstSpeedButtonMultipleModeEnabled;    
}

boolean ButtonControlPanelClass::isSecondSpeedButtonPressedAlone(void)
{
    if (buttonBuffer[2].getButtonCurrentPulseCounts() >= NUMBER_OF_CYCLES_TO_START_MONITORING_MULTIPLE_BUTTONS_PRESSED && 
        (buttonBuffer[1].getButtonCurrentPulseCounts() > 0 || buttonBuffer[3].getButtonCurrentPulseCounts() > 0 || buttonBuffer[0].getButtonCurrentPulseCounts() > 0))
    {
      secondSpeedButtonMultipleModeEnabled = true;
    }
    return secondSpeedButtonMultipleModeEnabled;    
}
        
boolean ButtonControlPanelClass::isThirdSpeedButtonPressedAlone(void)
{
    if (buttonBuffer[3].getButtonCurrentPulseCounts() >= NUMBER_OF_CYCLES_TO_START_MONITORING_MULTIPLE_BUTTONS_PRESSED && 
        (buttonBuffer[1].getButtonCurrentPulseCounts() > 0 || buttonBuffer[2].getButtonCurrentPulseCounts() > 0 || buttonBuffer[0].getButtonCurrentPulseCounts() > 0))
    {
      thirdSpeedButtonMultipleModeEnabled = true;
    }
    return thirdSpeedButtonMultipleModeEnabled;    
}  

boolean ButtonControlPanelClass::isLightButtonPressedAlone(void)
{
    if (buttonBuffer[0].getButtonCurrentPulseCounts() >= NUMBER_OF_CYCLES_TO_START_MONITORING_MULTIPLE_BUTTONS_PRESSED && 
        (buttonBuffer[1].getButtonCurrentPulseCounts() > 0 || buttonBuffer[2].getButtonCurrentPulseCounts() > 0 || buttonBuffer[3].getButtonCurrentPulseCounts() > 0))
    {
      lightButtonMultipleModeEnabled = true;
    }
    return lightButtonMultipleModeEnabled;    
}

boolean ButtonControlPanelClass::isFirstSpeedButtonMultiplePulsationsStatusValid(void)
{
    return !(firstSpeedButtonMultipleModeEnabled &&
            !firstSpeedButtonPressedBuffer &&
            !firstSpeedButtonLongPressPressedBuffer);
}

boolean ButtonControlPanelClass::isSecondSpeedButtonMultiplePulsationsStatusValid(void)
{
    return !(secondSpeedButtonMultipleModeEnabled &&
            !secondSpeedButtonPressedBuffer &&
            !secondSpeedButtonLongPressPressedBuffer);
} 

boolean ButtonControlPanelClass::isThirdSpeedButtonMultiplePulsationsStatusValid(void)
{
    return !(thirdSpeedButtonMultipleModeEnabled &&
            !thirdSpeedButtonPressedBuffer &&
            !thirdSpeedButtonLongPressPressedBuffer);
} 

boolean ButtonControlPanelClass::isLightButtonMultiplePulsationsStatusValid(void)
{
    return !(lightButtonMultipleModeEnabled &&
            !lightButtonPressedBuffer &&
            !lightButtonLongPressPressedBuffer);
} 

boolean ButtonControlPanelClass::isFirstSpeedButtonShortPressAsserted(void)
{
    return (buttonBuffer[1].getButtonCurrentPulseCounts() == 0 &&
            buttonBuffer[1].getButtonLastPulseCounts() >= MINIMUM_COUNT_FOR_SHORT_PRESS &&
            buttonBuffer[1].getButtonLastPulseCounts() < MAXIMUM_COUNT_FOR_SHORT_PRESS);    
}

boolean ButtonControlPanelClass::isSecondSpeedButtonShortPressAsserted(void)
{
    return (buttonBuffer[2].getButtonCurrentPulseCounts() == 0 &&
            buttonBuffer[2].getButtonLastPulseCounts() >= MINIMUM_COUNT_FOR_SHORT_PRESS &&
            buttonBuffer[2].getButtonLastPulseCounts() < MAXIMUM_COUNT_FOR_SHORT_PRESS);  
}

boolean ButtonControlPanelClass::isThirdSpeedButtonShortPressAsserted(void)
{
    return (buttonBuffer[3].getButtonCurrentPulseCounts() == 0 &&
            buttonBuffer[3].getButtonLastPulseCounts() >= MINIMUM_COUNT_FOR_SHORT_PRESS &&
            buttonBuffer[3].getButtonLastPulseCounts() < MAXIMUM_COUNT_FOR_SHORT_PRESS);   
}

boolean ButtonControlPanelClass::isLightButtonShortPressAsserted(void)
{
    return (buttonBuffer[0].getButtonCurrentPulseCounts() == 0 &&
            buttonBuffer[0].getButtonLastPulseCounts() >= MINIMUM_COUNT_FOR_SHORT_PRESS &&
            buttonBuffer[0].getButtonLastPulseCounts() < MAXIMUM_COUNT_FOR_SHORT_PRESS);   
}

boolean ButtonControlPanelClass::isFirstSpeedButtonLongPressAsserted(void)
{
    return (buttonBuffer[1].getButtonCurrentPulseCounts() >= MINIMUM_COUNT_FOR_LONG_PRESS); 
}

boolean ButtonControlPanelClass::isSecondSpeedButtonLongPressAsserted(void)
{
    return (buttonBuffer[2].getButtonCurrentPulseCounts() >= MINIMUM_COUNT_FOR_LONG_PRESS);   
}

boolean ButtonControlPanelClass::isThirdSpeedButtonLongPressAsserted(void)
{
    return (buttonBuffer[3].getButtonCurrentPulseCounts() >= MINIMUM_COUNT_FOR_LONG_PRESS);   
}

boolean ButtonControlPanelClass::isLightButtonLongPressAsserted(void)
{
    return (buttonBuffer[0].getButtonCurrentPulseCounts() >= MINIMUM_COUNT_FOR_LONG_PRESS);   
}

boolean ButtonControlPanelClass::areAllButtonsReleased(void)
{
    return (buttonBuffer[1].getButtonCurrentPulseCounts() == 0 && 
            buttonBuffer[2].getButtonCurrentPulseCounts() == 0 && 
            buttonBuffer[3].getButtonCurrentPulseCounts() == 0 && 
            buttonBuffer[0].getButtonCurrentPulseCounts() == 0);
}
