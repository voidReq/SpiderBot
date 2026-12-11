/**
 * @file   LightSensor.h
 * @brief  Reads the photoresistor value from the FPGA (light_pio).
 *
 * The FPGA charges the sensor pin every 82 us and counts how long the
 * photoresistor takes to drain it. Read() returns that time in 20 ns
 * clocks (0 to 4095), and it updates every 82 us.
 * Bright light = small value, dark = large value.
 */

#ifndef LIGHTSENSOR_H
#define LIGHTSENSOR_H

#include "MMap.h"

/*
*	Class LightSensor
*/
class LightSensor {
  private:
	MMap* m_map;

  public:
	LightSensor(MMap* mmio);	// Constructor
	int Read();					// latest reading (bigger = darker)
};

#endif
