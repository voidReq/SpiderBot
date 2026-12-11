/**
 * @file   LightSensor.cpp
 * @brief  Reads the photoresistor value from the FPGA (light_pio).
 */

#include "LightSensor.h"
#include "RegisterMap.h"

LightSensor::LightSensor(MMap* mmio) {
	m_map = mmio;
}

/**
 * @return  the latest light reading: bigger = darker
 */
int LightSensor::Read() {
	return m_map->RegisterRead(LIGHT_PIO_BASE) & 0xFFF;	// 12-bit reading
}
