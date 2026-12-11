/**
 * @file   LightTest.cpp
 * @brief  Prints the photoresistor reading from the DE10-Nano's ADC once a second.
 *         Based on the professor's adcTest_2.cpp. Press Ctrl+C to stop.
 *
 * Wiring (Arduino header): 3.3V -> photoresistor -> A0 -> 10k resistor -> GND
 * Build and run on the DE10:  g++ LightTest.cpp -o LightTest && sudo ./LightTest
 */

#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <iostream>
using namespace std;

// Physical base address of FPGA Devices
const unsigned int LW_BRIDGE_BASE 	= 0xFF200000;  // Base offset

// Length of memory-mapped IO window
const unsigned int LW_BRIDGE_SPAN 	= 0x00020000;  // Address map size

// Cyclone V FPGA device addresses
const unsigned int ADC_BASE		= 0x00000180;  // ADC offset (channel 0 = A0)

/**
 * Write a 4-byte value at the specified general-purpose I/O location.
 *
 * @param pBase	Base address returned by 'mmap'.
 * @parem offset	Offset where device is mapped.
 * @param value	Value to be written.
 */
void RegisterWrite(char *pBase, unsigned int reg_offset, int value)
{
	* (volatile unsigned int *)(pBase + reg_offset) = value;
}

/**
 * Read a 4-byte value from the specified general-purpose I/O location.
 *
 * @param pBase	Base address returned by 'mmap'.
 * @param offset	Offset where device is mapped.
 * @return		Value read.
 */
int RegisterRead(char *pBase, unsigned int reg_offset)
{
	return * (volatile unsigned int *)(pBase + reg_offset);
}

/**
 * Initialize general-purpose I/O
 *  - Opens access to physical memory /dev/mem
 *  - Maps memory into virtual address space
 *
 * @param fd	File descriptor passed by reference, where the result
 *			of function 'open' will be stored.
 * @return	Address to virtual memory which is mapped to physical,
 *          	or MAP_FAILED on error.
 */
char *Initialize(int *fd)
{
	// Open /dev/mem to give access to physical addresses
	*fd = open( "/dev/mem", (O_RDWR | O_SYNC));
	if (*fd == -1)			//  check for errors in openning /dev/mem
	{
        cout << "ERROR: could not open /dev/mem..." << endl;
        exit(1);
	}

   // Get a mapping from physical addresses to virtual addresses
   char *virtual_base = (char *)mmap (NULL, LW_BRIDGE_SPAN, (PROT_READ | PROT_WRITE), MAP_SHARED, *fd, LW_BRIDGE_BASE);
   if (virtual_base == MAP_FAILED)		// check for errors
   {
      cout << "ERROR: mmap() failed..." << endl;
      close (*fd);		// close memory before exiting
      exit(1);        // Returns 1 to the operating system;
   }
   return virtual_base;
}

/**
 * Close general-purpose I/O.
 *
 * @param pBase	Virtual address where I/O was mapped.
 * @param fd	File descriptor previously returned by 'open'.
 */
void Finalize(char *pBase, int fd)
{
	if (munmap (pBase, LW_BRIDGE_SPAN) != 0)
	{
      cout << "ERROR: munmap() failed..." << endl;
      exit(1);
	}
   close (fd); 	// close memory
}

int main()
{
	// Initialize
	int fd;
	char *pBase = Initialize(&fd);

	// Enable continuous updating
	RegisterWrite(pBase, ADC_BASE+4, 1);
	usleep(10000); //allow 10ms for first conversion

	// 0 to 4095, about 1 per millivolt on A0: brighter = bigger
	for (int count = 0; count < 100; count++) {
		int light = RegisterRead(pBase, ADC_BASE) & 0x0FFF;
		cout << "Light (A0) = " << light << endl;
		sleep(1);
	}

	// Done
	Finalize(pBase, fd);
}
