#include <Arduino.h>
#include <Debouncedbutton.h>

const uint32_t DELAY_TIME_MS = 10;

uint32_t lastTimestamp_ms;

DebouncedButtonClass Button1 = DebouncedButtonClass(2, true, true, 5, 10);
DebouncedButtonClass Button2 = DebouncedButtonClass(3, true, true, 5, 10);
DebouncedButtonClass Button3 = DebouncedButtonClass(4, true, true, 5, 10);
DebouncedButtonClass Button4 = DebouncedButtonClass(5, true, true, 5, 10);

void setup()
{
  Serial.begin(9600);
  Button1.FSMInit();
  Button2.FSMInit();
  Button3.FSMInit();
  Button4.FSMInit();
  lastTimestamp_ms = millis();
}

void loop()
{

  if (millis() - lastTimestamp_ms >= DELAY_TIME_MS)
  {
    Serial.println("Button 1 current pulses: "  + String(Button1.getButtonCurrentPulseCounts()) + ". Button 1 last pulses: " + String(Button1.getButtonLastPulseCounts()));
    Serial.println("Button 2 current pulses: "  + String(Button2.getButtonCurrentPulseCounts()) + ". Button 2 last pulses: " + String(Button2.getButtonLastPulseCounts()));
    Serial.println("Button 3 current pulses: "  + String(Button3.getButtonCurrentPulseCounts()) + ". Button 3 last pulses: " + String(Button3.getButtonLastPulseCounts()));
    Serial.println("Button 4 current pulses: "  + String(Button4.getButtonCurrentPulseCounts()) + ". Button 4 last pulses: " + String(Button4.getButtonLastPulseCounts()));
    Serial.println("...................................................");
    lastTimestamp_ms = millis();
  }
  Button1.FSMrun();
  Button2.FSMrun();
  Button3.FSMrun();
  Button4.FSMrun();
}
