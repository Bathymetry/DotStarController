/*

*/

#define WITH_DEBUG 0

#include <Adafruit_DotStar.h>
#include <SPI.h>
#include "DebounceButton.h"
#include "DotStarBreather.h"
#include "DotStarDimmer.h"

int POWER_CHECK_PIN = 9;
DebounceButton powerButton(POWER_CHECK_PIN);

#define NUM_PIXELS 72
Adafruit_DotStar strip(NUM_PIXELS, DOTSTAR_BRG);

const unsigned long BREATH_TIME_IN = 5000;
const unsigned long BREATH_TIME_HOLD = 10;
const unsigned long BREATH_TIME_OUT = 5000;
const float BREATH_RADIUS_MIN = 1.5f;
const float BREATH_RADIUS_MAX = 15.f;
DotStarBreather breatherModule;

const int FADE_CONTROL_PIN = A7;
const uint8_t MIN_BRIGHTNESS = 20;
const uint8_t MAX_BRIGHTNESS = 200;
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

  breatherModule.setup(
    NUM_PIXELS,
    BREATH_TIME_IN, BREATH_TIME_HOLD, BREATH_TIME_OUT,
    BREATH_RADIUS_MIN, BREATH_RADIUS_MAX
  );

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
      breatherModule.reset(strip);
    }
  }

  if (isPowerOn)
  {
    dimmerModule.loop_enabled(strip);
  }
  else
  {
    dimmerModule.loop_disabled(strip);

    float dimmerVoltage = dimmerModule.getNormalizedVoltage();
    breatherModule.loop(strip, dimmerVoltage);
  }

}
