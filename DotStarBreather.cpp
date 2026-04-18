
#include "DotStarBreather.h"

const uint32_t DOTSTAR_BLACK = Adafruit_DotStar::Color(0, 0, 0);
const uint32_t DOTSTAR_WHITE = Adafruit_DotStar::Color(255, 255, 255);
const float DISABLE_VOLTAGE = 0.5f;

void DotStarBreather::setup(uint16_t inNumPixels, unsigned long inTimeIn, unsigned long inTimeHold, unsigned long inTimeOut, float inMinRadius, float inMaxRadius)
{
  numPixels = inNumPixels;

  timeIn = inTimeIn;
  timeHold = inTimeHold;
  timeOut = inTimeOut;

  minRadius = inMinRadius;
  maxRadius = inMaxRadius;
}

void DotStarBreather::reset(Adafruit_DotStar &strip)
{
  state = BreathState::BREATH_IN;
  timeStart = millis();

  strip.fill(DOTSTAR_BLACK);
  strip.setBrightness(255);
}

void DotStarBreather::disable(Adafruit_DotStar &strip)
{
  state = BreathState::BREATH_DISABLED;
  timeStart = millis();

  strip.fill(DOTSTAR_BLACK);
  strip.setBrightness(255);
  strip.show();
}

inline float easeQuad(float x)
{
  return (x < 0.5f)? 2.f * x * x : 1.f - pow(-2.f * x + 2, 2) / 2.f;
}

inline void setPixel(Adafruit_DotStar &strip, const int i, const float distance, const float curRadius)
{
  if (distance <= curRadius)
  {
    float interp = 1.f - constrain(distance/curRadius, 0.f, 1.f);
    uint8_t pixelBrightness = round(easeQuad(interp) * 255.f);
    uint32_t pixelColor = Adafruit_DotStar::Color(pixelBrightness, pixelBrightness, pixelBrightness);
    strip.setPixelColor(i, pixelColor);
  }
  else
  {
    strip.setPixelColor(i, DOTSTAR_BLACK);
  }
}

void DotStarBreather::loop(Adafruit_DotStar &strip, float dimmerVoltage)
{
  switch (state)
  {
    case BreathState::BREATH_DISABLED:
      loop_disabled(strip, dimmerVoltage);
      break;

    default:
      loop_enabled(strip, dimmerVoltage);
      break;
  }
}

void DotStarBreather::loop_enabled(Adafruit_DotStar &strip, float dimmerVoltage)
{
  if (dimmerVoltage <= DISABLE_VOLTAGE)
  {
    disable(strip);
    return;
  }

  unsigned long timeCur = millis();
  unsigned long dt = timeCur - timeStart;

  if (dt >= getBreathTime())
  {
    // reset the start timer b/c we're entering a new state
    dt = 0;
    timeStart = timeCur;

    switch (state)
    {
      case BreathState::BREATH_IN:
        state = BreathState::BREATH_HOLDIN; break;
      case BreathState::BREATH_HOLDIN:
        state = BreathState::BREATH_OUT; break;
      case BreathState::BREATH_OUT:
        state = BreathState::BREATH_HOLDOUT; break;
      case BreathState::BREATH_HOLDOUT:
        state = BreathState::BREATH_IN; break;
    }
  }

  switch (state)
  {
    case BreathState::BREATH_HOLDIN:
    case BreathState::BREATH_HOLDOUT:
      delay(timeHold);
      break;

    case BreathState::BREATH_IN:
    case BreathState::BREATH_OUT:
      unsigned long breathTime = getBreathTime();
      float interp = constrain(((float)dt)/((float)breathTime), 0.f, 1.f);
      
      if (state == BreathState::BREATH_OUT)
      {
        interp = 1.f - interp;
      }

      interp = easeQuad(interp);

      float curRadius = (maxRadius - minRadius) * interp + minRadius;

      {
        int halfPixels = numPixels/2;
        
        // first part
        for (int i = 0; i < halfPixels; ++i)
        {
          float distance = (float)(halfPixels - i);
          setPixel(strip, i, distance, curRadius);
        }

        // set center if we have one
        if ( numPixels % 2 == 1 )
        {
          strip.setPixelColor(halfPixels, DOTSTAR_WHITE);
        }

        int secondStart = ( numPixels % 2 == 1 )? halfPixels+1: halfPixels;
        for (int i = secondStart; i < numPixels; ++i)
        {
          float distance = (float)(i - halfPixels);
          setPixel(strip, i, distance, curRadius);
        }

        //const float cMinBrightness = 20.f;
        //const float cMaxBrightness = 100.f;
        //uint8_t brightness = (uint8_t)round((cMaxBrightness - cMinBrightness) * interp + cMinBrightness);
        strip.setBrightness(50);
      }

      strip.show();
  }
}

void DotStarBreather::loop_disabled(Adafruit_DotStar &strip, float dimmerVoltage)
{
  if (dimmerVoltage > DISABLE_VOLTAGE)
  {
    reset(strip);
  }
  else
  {
    delay(250);
  }
}