#ifndef DOTSTAR_DIMMER
#define DOTSTAR_DIMMER

#include <Arduino.h>
#include <Adafruit_DotStar.h>

class DotStarDimmer
{
public:
  void setup(uint16_t inNumPixels, int inFadePin, uint8_t inMinBrightness, uint8_t inMaxBrightness);
  void reset(Adafruit_DotStar &strip);
  void loop_disabled(Adafruit_DotStar &strip);
  void loop_enabled(Adafruit_DotStar &strip);
  float getNormalizedVoltage() const;

private:
  float readDimmerVoltage() const;

private:
  uint16_t numPixels;
  int fadePin;
  uint8_t minBrightness = 0;
  uint8_t maxBrightness = 255;
  bool bForceRefresh = false;
  float previousVoltage = 0.f;
};

#endif