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
    if (TheButtons.areAllButtonsReleasedPressed())
    {
        //Serial.println(F("All buttons released"));
        toPrintLine = true;
    }  
    if (TheButtons.isFirstSpeedButtonPressed())
    {
       Serial.println(F("First speed button pressed"));
       toPrintLine = true;
    }
    if (TheButtons.isSecondSpeedButtonPressed())
    {
       Serial.println(F("Second speed button pressed"));
       toPrintLine = true;
    }
    if (TheButtons.isThirdSpeedButtonPressed())
    {
       Serial.println(F("Third speed button pressed"));
       toPrintLine = true;
    }
    if (TheButtons.isLightButtonPressed())
    {
       Serial.println(F("Light button pressed"));
       toPrintLine = true;
    }
    if (TheButtons.isFirstSpeedButtonLongPressPressed())
    {
       Serial.println(F("First speed button long press pressed"));
       toPrintLine = true;
    }
    if (TheButtons.isSecondSpeedButtonLongPressPressed())
    {
       Serial.println(F("Second speed button long press pressed"));
       toPrintLine = true;
    }
    if (TheButtons.isThirdSpeedButtonLongPressPressed())
    {
       Serial.println(F("Third speed button long press pressed"));
       toPrintLine = true;
    }
    if (TheButtons.isLightButtonLongPressPressed())
    {
       Serial.println(F("Light button long press pressed"));
       toPrintLine = true;
    }
    if (TheButtons.areFirstAndSecondSpeedsButtonsLongPressPressed())
    {
       Serial.println(F("First and second speed buttons long press pressed"));
       toPrintLine = true;
    }
    if (TheButtons.areFirstAndThirdSpeedsButtonsLongPressPressed())
    {
       Serial.println(F("First and third speed buttons long press pressed"));
       toPrintLine = true;
    }
    if (TheButtons.areSecondAndThirdSpeedsButtonsLongPressPressed())
    {
       Serial.println(F("Second and third speed buttons long press pressed"));
       toPrintLine = true;
    }
    if (TheButtons.areFirstSecondAndThirdSpeedsButtonsLongPressPressed())
    {
       Serial.println(F("First, second and third speed buttons long press pressed"));
       toPrintLine = true;
    }
    if (TheButtons.areFirstSpeedAndLightButtonsLongPressPressed())
    {
       Serial.println(F("First speed and light buttons long press pressed"));
       toPrintLine = true;
    }
    if (TheButtons.areSecondSpeedAndLightButtonsLongPressPressed())
    {
       Serial.println(F("Second speed and light buttons long press pressed"));
       toPrintLine = true;
    }
    if (TheButtons.areThirdSpeedAndLightButtonsLongPressPressed())
    {
       Serial.println(F("Third speed and light buttons long press pressed"));
       toPrintLine = true;
    }
    if (TheButtons.areFirstSecondSpeedsAndLightButtonsLongPressPressed())
    {
       Serial.println(F("First and second speed and light buttons long press pressed"));
       toPrintLine = true;
    }
    if (TheButtons.areFirstThirdSpeedsAndLightButtonsLongPressPressed())
    {
       Serial.println(F("First and third speed and light buttons long press pressed"));
       toPrintLine = true;
    }
    if (TheButtons.areSecondThirdSpeedsAndLightButtonsLongPressPressed())
    {
       Serial.println(F("Second and third speed and light buttons long press pressed"));
       toPrintLine = true;
    }
    if (TheButtons.areFirstSecondThirdSpeedsAndLightButtonsLongPressPressed())
    {
       Serial.println(F("All buttons long press pressed"));
       toPrintLine = true;
    }
    if (toPrintLine)
    {
        //Serial.println(F("..................................................."));
    }
    TheButtons.FSMRun();    
}
