#ifndef DOTSTAR_BREATHER
#define DOTSTAR_BREATHER

#include <Arduino.h>
#include <Adafruit_DotStar.h>

class DotStarBreather
{
public:
  void setup(uint16_t inNumPixels, unsigned long inTimeIn, unsigned long inTimeHold, unsigned long inTimeOut, float inMinRadius, float inMaxRadius);
  void reset(Adafruit_DotStar &strip);
  void loop(Adafruit_DotStar &strip, float dimmerVoltage);

private:
  void disable(Adafruit_DotStar &strip);
  void loop_enabled(Adafruit_DotStar &strip, float dimmerVoltage);
  void loop_disabled(Adafruit_DotStar &strip, float dimmerVoltage);

  inline unsigned long getBreathTime() const
  {
    switch (state)
    {
      case BreathState::BREATH_IN:
        return timeIn;
      case BreathState::BREATH_HOLDIN:
      case BreathState::BREATH_HOLDOUT:
        return timeHold;
      case BreathState::BREATH_OUT:
        return timeOut;
      case BreathState::BREATH_DISABLED:
        return 0.f;
    }
  }

private:
  uint16_t numPixels;
  float minRadius = 1.f;
  float maxRadius = 20.f;

  unsigned long timeIn;
  unsigned long timeHold;
  unsigned long timeOut;
  unsigned long timeStart;

  enum BreathState
  {
    BREATH_IN = 0,
    BREATH_HOLDIN,
    BREATH_OUT,
    BREATH_HOLDOUT,
    BREATH_DISABLED
  } state = BreathState::BREATH_IN;
};

#endif