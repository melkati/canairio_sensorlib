#ifndef Scd4xSensor_h
#define Scd4xSensor_h

#include <SensirionI2cScd4x.h>
#include <Wire.h>

/**
 * @brief Official Sensirion SCD4x driver plus a single shot that does not block.
 *
 * measureSingleShot() of the official driver waits 5 s for the measurement to end. A low
 * power application needs that time to sleep.
 */
class Scd4xSensor : public SensirionI2cScd4x {
 public:
  void begin(TwoWire &bus, uint8_t address = SCD41_I2C_ADDR_62) {
    _bus = &bus;
    _address = address;
    SensirionI2cScd4x::begin(bus, address);
  }

  /**
   * @brief Start a single shot and return at once (SCD41 and SCD43 only, sensor idle).
   *
   * The result is ready about 5 s later: check getDataReadyStatus() and then call
   * readMeasurement(). Do not send other commands to the sensor in the meantime.
   * @return 0 on success, an error code otherwise.
   */
  int16_t startSingleShot() {
    uint8_t buffer[2];
    SensirionI2CTxFrame frame = SensirionI2CTxFrame::createWithUInt16Command(
        SCD4X_MEASURE_SINGLE_SHOT_CMD_ID, buffer, sizeof(buffer));
    return SensirionI2CCommunication::sendFrame(_address, frame, *_bus);
  }

 private:
  // Private in the official driver
  TwoWire *_bus = nullptr;
  uint8_t _address = SCD41_I2C_ADDR_62;
};

#endif
