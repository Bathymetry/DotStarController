/*

*/

#define WITH_DEBUG 0

#include <Adafruit_DotStar.h>
#include <SPI.h>
#include "DebounceButton.h"
#include "DotStarDimmer.h"

int POWER_CHECK_PIN = 9;
DebounceButton powerButton(POWER_CHECK_PIN);

int FADE_CONTROL_PIN = A7;

#define NUM_PIXELS 72
const uint8_t MIN_BRIGHTNESS = 20;
const uint8_t MAX_BRIGHTNESS = 200;
Adafruit_DotStar strip(NUM_PIXELS, DOTSTAR_BRG);

DotStarDimmer dimmerModule;

// the setup function runs once when you press reset or power the board
void setup()
{
  Serial.begin(9600);

  pinMode(LED_BUILTIN, OUTPUT);     // initialize digital pin LED_BUILTIN as an output.
  digitalWrite(LED_BUILTIN, LOW);   // turn the LED off by making the voltage LOW

  powerButton.setup();

  strip.begin();
  strip.show();

  dimmerModule.setup(NUM_PIXELS, FADE_CONTROL_PIN, MIN_BRIGHTNESS, MAX_BRIGHTNESS);
  dimmerModule.reset(strip);
}

// the loop function runs over and over again forever
void loop()
{
  bool isPowerOn = powerButton.getState() == 1;
  
  if (powerButton.checkIfChanged()) // this updates the button
  {
    // since button was just updated, refresh the value of this variable
    isPowerOn = powerButton.getState() == 1;

    if (isPowerOn)
    {
      dimmerModule.reset(strip);
    }
    else
    {
      strip.setBrightness(0);
      strip.show();
    }
  }

  if (isPowerOn)
  {
    dimmerModule.loop(strip);
  }

  delay(50);
}
