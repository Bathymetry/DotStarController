
#include <Arduino.h>
#include <math.h>
#include "DotStarBreather.h"

void DotStarBreather::setup(unsigned long inMSBreathIn, unsigned long inMSBreathHold, unsigned long inMSBreathOut, int inStripLength)
{
  msBreathIn = inMSBreathIn;
  msBreathHold = inMSBreathHold;
  msBreathOut = inMSBreathOut;
  
  stripLength = inStripLength;
  if (halfStrip != nullptr)
  {
    delete[] halfStrip;
  }
  if (stripLength > 2)
  {
    halfStripLen = stripLength / 2;
    halfStrip = new uint8_t[halfStripLen];
  }
  else
  {
    halfStripLen = 0;
  }

  reset();
}

void  DotStarBreather::reset()
{
  state = BreathState::BREATHE_IN;
  lastTick = millis();
}

void DotStarBreather::loop(Adafruit_DotStar &strip)
{
  if (stripLength < 3)
  {
    return;
  }

  unsigned long curTick = millis();
  unsigned long dt = curTick - lastTick;

  // check for needing to switch state
  if (dt > getCurBreathTime())
  {
    Serial.print(dt);
    Serial.print(" | ");
    Serial.print(getCurBreathTime());

    switch (state)
    {
      case BreathState::BREATHE_IN:
        Serial.println(" -> OUT");
        state = BreathState::BREATHE_OUT;
        break;
      case BreathState::BREATHE_HOLD:
        state = BreathState::BREATHE_OUT; break;
      case BreathState::BREATHE_OUT:
        Serial.println(" -> IN");
        state = BreathState::BREATHE_IN;
        break;
      default:
        state = BreathState::BREATHE_IN; break;
    }

    // since we switched state, reset the timer
    lastTick = curTick;
  }

  switch (state)
  {
    case BreathState::BREATHE_HOLD:
      delay(20);
      break;
      
    case BreathState::BREATHE_IN:
    case BreathState::BREATHE_OUT:
      unsigned long breathTime = getCurBreathTime();

      float interp = ((float)dt)/((float)breathTime);
      switch (state)
      {
        case BreathState::BREATHE_OUT:
          interp = 1.f - interp;
          break;

        default:
          break;
      }
   
      for ( int i = 0; i < halfStripLen; ++i)
      {
        float x = ((float)i)/((float)halfStripLen); // x is how close i is to halfStripLen
        float fBrightness = sin(M_PI*((x - interp) + 0.5f))/2 + 0.5f;  // brightness as 0..1

        uint8_t brightness = constrain(floor(255.f * fBrightness), 0, 255);
        halfStrip[i] = brightness;
      }

      // fill top half
      for (int i = 0, hi = halfStripLen-1; hi >= 0; ++i, --hi)
      {
        uint8_t b = halfStrip[hi];
        strip.setPixelColor(i, b,b,b );
      }

      // set center pixel if there is one
      if (halfStripLen % 2 == 1)
      {
        uint8_t b = halfStrip[halfStripLen - 1];
        strip.setPixelColor(halfStripLen, b,b,b);
      }

      // fill bottom half
      for (int hi = 0, i = (halfStripLen % 2 == 1)? halfStripLen+1 : halfStripLen; i < stripLength; ++hi, ++i)
      {
        uint8_t b = halfStrip[hi];
        strip.setPixelColor(i, b,b,b);
      }

      strip.show();

      break;
  }
}
