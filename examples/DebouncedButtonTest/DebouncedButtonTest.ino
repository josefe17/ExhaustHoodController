#include <Arduino.h>
#include <Debouncedbutton.h>

DebouncedButtonClass Button1 = DebouncedButtonClass(2, false, true, 5, 10);
DebouncedButtonClass Button2 = DebouncedButtonClass(3, false, true, 5, 10);
DebouncedButtonClass Button3 = DebouncedButtonClass(4, false, true, 5, 10);
DebouncedButtonClass Button4 = DebouncedButtonClass(5, false, true, 5, 10);

void setup()
{
  Serial.begin(115200);
  Button1.FSMInit();
  Button2.FSMInit();
  Button3.FSMInit();
  Button4.FSMInit();
}

void loop()
{
  if (Button1.getButtonCurrentPulseCounts() || Button1.getButtonLastPulseCounts())
  {
    Serial.println("Button 1 current pulses: "  + String(Button1.getButtonCurrentPulseCounts()) + ". Button 1 last pulses: " + String(Button1.getButtonLastPulseCounts()));
  }
  if (Button2.getButtonCurrentPulseCounts() || Button2.getButtonLastPulseCounts())
  {
  Serial.println("Button 2 current pulses: "  + String(Button2.getButtonCurrentPulseCounts()) + ". Button 2 last pulses: " + String(Button2.getButtonLastPulseCounts()));
  }
  if (Button3.getButtonCurrentPulseCounts() || Button3.getButtonLastPulseCounts())
  {    
  Serial.println("Button 3 current pulses: "  + String(Button3.getButtonCurrentPulseCounts()) + ". Button 3 last pulses: " + String(Button3.getButtonLastPulseCounts()));
  }
  if (Button4.getButtonCurrentPulseCounts() || Button4.getButtonLastPulseCounts())
  {    
  Serial.println("Button 4 current pulses: "  + String(Button4.getButtonCurrentPulseCounts()) + ". Button 4 last pulses: " + String(Button4.getButtonLastPulseCounts()));
  }
  if (Button1.getButtonCurrentPulseCounts() || Button1.getButtonLastPulseCounts() || Button2.getButtonCurrentPulseCounts() || Button2.getButtonLastPulseCounts() || Button3.getButtonCurrentPulseCounts() || Button3.getButtonLastPulseCounts() || Button4.getButtonCurrentPulseCounts() || Button4.getButtonLastPulseCounts())
  {
    Serial.println("...................................................");
  }
  Button1.FSMrun();
  Button2.FSMrun();
  Button3.FSMrun();
  Button4.FSMrun();
}
