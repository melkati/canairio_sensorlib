// CanAirIO sensorlib — generic CO2 compensation helpers.
#include <math.h>
#include <string.h>

#include "Sensors.hpp"

// Altitude compensation for CO2 sensors without Pressure atm or Altitude compensation
void Sensors::CO2correctionAlt() {
  DEBUG("-->[SLIB] CO2 altitude original\t:", String(CO2Val).c_str());
  float CO2cor = (0.016 * ((1013.25 - hpa) / 10) * (CO2Val - 400)) +
                 CO2Val;  // Increment of 1.6% for every hpa of difference at sea level
  CO2Val = round(CO2cor);
  DEBUG("-->[SLIB] CO2 compensated\t:", String(CO2Val).c_str());
}

/// hPa hectopascal calculation based on the altitude. See CO2AltitudeOffset setter
float Sensors::hpaCalculation(float altitude) {
  DEBUG("-->[SLIB] CO2 altitude offset\t:", String(altitude).c_str());
  float hpa =
      1012 - 0.118 * altitude +
      0.00000473 * altitude *
          altitude;  // Quadratic regression formula obtained PA (hpa) from high above the sea
  DEBUG("-->[SLIB] CO2 pressure (hPa)\t:", String(hpa).c_str());
  return hpa;
}

/**
 * @brief Read the SCD4x feature set word (get_sensor_variant, 0x202F) into scd4xFeatureSet.
 * Needs the sensor idle (no periodic measurement running).
 * @return true on success. Bit 12 of the word is the variant: 0 SCD40, 1 SCD41.
 */
#if SLIB_HAS_SCD4X
bool Sensors::readSCD4xFeatureSet() {
  uint16_t featureSet = 0;
  uint16_t error = scd4x.getSensorVariantRaw(featureSet);
  if (error) {
    DEBUG("[W][SLIB] SCD4x get variant error\t:", String(error).c_str());
    scd4xFeatureSet = 0;
    return false;
  }
  scd4xFeatureSet = featureSet;
  return true;
}
#else
bool Sensors::readSCD4xFeatureSet() { return false; }
#endif

/**
 * @brief Detect the SCD4x model. Needs the sensor idle (no periodic measurement running).
 * @return "SCD40", "SCD41", or "NONE" when the sensor does not answer.
 */
String Sensors::getSCD4xModel() {
  if (!readSCD4xFeatureSet()) {
    scd4xModel = "NONE";
  } else {
    scd4xModel = ((scd4xFeatureSet & 0x1000) >> 12) ? "SCD41" : "SCD40";
  }
  return scd4xModel;
}
