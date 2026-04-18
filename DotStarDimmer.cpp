
#include "DotStarDimmer.h"

const float V_REF = 5.0;     // Analog reference voltage (e.g., 5V or 3.3V)
const float R_BITS = 10.0;   // ADC resolution (bits)
const float ADC_STEPS = (1 << int(R_BITS)) - 1; // Number of steps (2^R_BITS - 1)
const float THRESHOLD_DV = 0.02f;
const uint32_t DOTSTAR_WHITE = Adafruit_DotStar::Color(255, 255, 255);

void DotStarDimmer::setup(uint16_t inNumPixels, int inFadePin, uint8_t inMinBrightness, uint8_t inMaxBrightness)
{
  numPixels = inNumPixels;
  fadePin = inFadePin;
  minBrightness = inMinBrightness;
  maxBrightness = inMaxBrightness;
}

void DotStarDimmer::reset(Adafruit_DotStar &strip)
{
  strip.fill(DOTSTAR_WHITE);
  bForceRefresh = true;
}

float DotStarDimmer::getNormalizedVoltage() const
{
  float normalizedVoltage = previousVoltage / V_REF;
  constrain(normalizedVoltage, 0.f, 1.f);
  return normalizedVoltage;
}

float DotStarDimmer::readDimmerVoltage() const
{
  int fadeRaw = analogRead(fadePin);
  
  float voltage = (fadeRaw / ADC_STEPS) * V_REF; // Convert to voltage
  constrain(voltage, 0.f, V_REF);
  
  return voltage;
}

void DotStarDimmer::loop_disabled(Adafruit_DotStar &strip)
{
  previousVoltage = readDimmerVoltage();
}

void DotStarDimmer::loop_enabled(Adafruit_DotStar &strip)
{
  float voltage = readDimmerVoltage();

  float dv = fabs(voltage - previousVoltage);
  if (bForceRefresh || dv >= THRESHOLD_DV)
  {
    previousVoltage = voltage;

    float brightnessRange = (float)(maxBrightness - minBrightness);
    float wipe = previousVoltage/V_REF;
    uint8_t brightness = (uint8_t)round(brightnessRange * wipe) + minBrightness;

    strip.setBrightness(brightness);
    strip.show();

    bForceRefresh = false;
  }

  delay(50);
}