#include <Arduino.h>
#include <ButtonControlPanel.h>

ButtonControlPanelClass TheButtons = ButtonControlPanelClass(2, false, true, 3, false, true, 4, false, true, 5, false, true);

void setup()
{
  Serial.begin(115200);
  TheButtons.FSMInit();
}

void loop()
{
    boolean toPrintLine = false;
    if (TheButtons.areAllButtonsReleasedAsserted())
    {
        Serial.println("All buttons released");
        toPrintLine = true;
    }  
    if (TheButtons.isFirstSpeedButtonAsserted())
    {
       Serial.println("First speed button asserted");
       toPrintLine = true;
    }
    if (TheButtons.isSecondSpeedButtonAsserted())
    {
       Serial.println("Second speed button asserted");
       toPrintLine = true;
    }
    if (TheButtons.isThirdSpeedButtonAsserted())
    {
       Serial.println("Third speed button asserted");
       toPrintLine = true;
    }
    if (TheButtons.isLightButtonAsserted())
    {
       Serial.println("Light button asserted");
       toPrintLine = true;
    }
    if (TheButtons.isFirstSpeedButtonLongPressAsserted())
    {
       Serial.println("First speed button long press asserted");
       toPrintLine = true;
    }
    if (TheButtons.isSecondSpeedButtonLongPressAsserted())
    {
       Serial.println("Second speed button long press asserted");
       toPrintLine = true;
    }
    if (TheButtons.isThirdSpeedButtonLongPressAsserted())
    {
       Serial.println("Third speed button long press asserted");
       toPrintLine = true;
    }
    if (TheButtons.isLightButtonLongPressAsserted())
    {
       Serial.println("Light button long press asserted");
       toPrintLine = true;
    }
    if (TheButtons.areFirstAndSecondSpeedsButtonsLongPressAsserted())
    {
       Serial.println("First and second speed buttons long press asserted");
       toPrintLine = true;
    }
    if (TheButtons.areFirstAndThirdSpeedsButtonsLongPressAsserted())
    {
       Serial.println("First and third speed buttons long press asserted");
       toPrintLine = true;
    }
    if (TheButtons.areSecondAndThirdSpeedsButtonsLongPressAsserted())
    {
       Serial.println("Second and third speed buttons long press asserted");
       toPrintLine = true;
    }
    if (TheButtons.areFirstSecondAndThirdSpeedsButtonsLongPressAsserted())
    {
       Serial.println("First, second and third speed buttons long press asserted");
       toPrintLine = true;
    }
    if (TheButtons.areFirstSpeedAndLightButtonsLongPressAsserted())
    {
       Serial.println("First speed and light buttons long press asserted");
       toPrintLine = true;
    }
    if (TheButtons.areSecondSpeedAndLightButtonsLongPressAsserted())
    {
       Serial.println("Second speed and light buttons long press asserted");
       toPrintLine = true;
    }
    if (TheButtons.areThirdSpeedAndLightButtonsLongPressAsserted())
    {
       Serial.println("Third speed and light buttons long press asserted");
       toPrintLine = true;
    }
    if (TheButtons.areFirstSecondSpeedsAndLightButtonsLongPressAsserted())
    {
       Serial.println("First and second speed and light buttons long press asserted");
       toPrintLine = true;
    }
    if (TheButtons.areFirstThirdSpeedsAndLightButtonsLongPressAsserted())
    {
       Serial.println("First and third speed and light buttons long press asserted");
       toPrintLine = true;
    }
    if (TheButtons.areSecondThirdSpeedsAndLightButtonsLongPressAsserted())
    {
       Serial.println("Second and third speed and light buttons long press asserted");
       toPrintLine = true;
    }
    if (TheButtons.areFirstSecondThirdSpeedsAndLightButtonsLongPressAsserted())
    {
       Serial.println("All buttons long press asserted");
       toPrintLine = true;
    }
    if (toPrintLine)
    {
        Serial.println("...................................................");
    }
    TheButtons.FSMRun();
}
