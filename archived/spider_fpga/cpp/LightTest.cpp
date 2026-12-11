/**
 * @file   LightTest.cpp
 * @brief  Reads the photoresistor value from pio_range and prints it.
 *         Press 'r' to read, 's' to stop.
 *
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
const unsigned int LW_BRIDGE_BASE = 0xFF200000;  // Base offset

// Length of memory-mapped IO window
const unsigned int LW_BRIDGE_SPAN = 0x00005000;  // Address map size

// Photoresistor reading offset (pio_range)
const unsigned int RANGE_BASE = 0x00000180;

/**
 * Initialize general-purpose I/O
 *  - Opens access to physical memory /dev/mem
 *  - Maps memory into virtual address space
 *
 * @param fd	File descriptor passed by reference, where the result
 *			of function 'open' will be stored.
 * @return	Address to virtual memory which is mapped to physical, or MAP_FAILED on error.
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

/**
 * Read a 4-byte value from the specified general-purpose I/O location.
 *
 * @param pBase		Base address returned by 'mmap'.
 * @param offset	Offset where device is mapped.
 * @return		Value read.
 */
int RegisterRead(char *pBase, unsigned int reg_offset)
{
    return *(volatile unsigned int *)(pBase + reg_offset);
}

/**
 * Read the photoresistor.
 *
 * @param pBase	Base address returned by 'mmap'.
 * @return	How long the sensor pin took to drain, in 20 ns steps (0 to 4095).
 *		Bright = small number, dark = big number.
 */
int ReadRange(char *pBase)
{
    return RegisterRead(pBase, RANGE_BASE);
}

int main()
{
    int fd;
    char *pBase = Initialize(&fd);

    char choice = ' ';
    while (choice != 's') {
        cout << "Press 'r' to read the light sensor, 's' to stop: ";
        cin >> choice;
        if (choice == 'r') {
            cout << "Light reading: " << ReadRange(pBase) << endl;
        }
    }

    Finalize(pBase, fd);
    return 0;
}
