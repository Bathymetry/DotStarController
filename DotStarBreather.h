#ifndef DOTSTAR_BREATHER
#define DOTSTAR_BREATHER

#include <Adafruit_DotStar.h>

class DotStarBreather
{
public:
  void setup(unsigned long inMSBreathIn, unsigned long inMSBreathHold, unsigned long inMSBreathOut, int inStripLength);
  void loop(Adafruit_DotStar &strip);
  void reset();

private:
  inline unsigned long getCurBreathTime() const
  {
    switch (state)
    {
      case BreathState::BREATHE_IN:
        return msBreathIn;
      case BreathState::BREATHE_HOLD:
        return msBreathHold;
      case BreathState::BREATHE_OUT:
        return msBreathOut;
      default:
        return 0;
    }
  }

private:
  unsigned long lastTick = 0;
  unsigned long msBreathIn;
  unsigned long msBreathHold;
  unsigned long msBreathOut;
  
  int stripLength;

  int halfStripLen;
  uint8_t *halfStrip = nullptr;

  enum BreathState
  {
    BREATHE_IN,
    BREATHE_HOLD,
    BREATHE_OUT,
  } state = BreathState::BREATHE_IN;
};

#endif