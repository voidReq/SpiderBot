/**
 * @file   Main.cpp
 * @brief  Prints the photoresistor reading 5 times a second.
 *         Cover the sensor to see DARK. Press Ctrl+C to stop.
 */

#include <iostream>
#include <unistd.h>
#include "MMap.h"
#include "LightSensor.h"

using namespace std;

int main(int argc, char *argv[]) {
	MMap *m_map = new MMap();
	LightSensor *light = new LightSensor(m_map);

	usleep(200000);					// let the FPGA finish a full reading first
	int normal = light->Read();		// reading in the room's normal light
	cout << "Normal light reading: " << normal << endl;

	while (true) {
		int value = light->Read();
		cout << value;
		if (value > 2 * normal + 10) cout << "  DARK";	// well over twice as dark as the room
		cout << endl;
		usleep(200000);				// 5 readings per second
	}
}
