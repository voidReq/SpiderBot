# Builds the light sensor test program

TARGET = light

# ARM cross compiler if installed, otherwise plain g++ (e.g. on the board)
CROSS_COMPILE ?= $(shell command -v arm-linux-gnueabihf-g++ >/dev/null 2>&1 && echo arm-linux-gnueabihf-)
CFLAGS = -g -Wall -std=gnu++11
LDFLAGS = -g -Wall -lstdc++ -lrt
CC = $(CROSS_COMPILE)g++

all: $(TARGET)

$(TARGET): Main.o MMap.o LightSensor.o
	$(CC) $(LDFLAGS) $^ -o $@

%.o : %.cpp
	$(CC) $(CFLAGS) -c $< -o $@

.PHONY: clean
clean:
	rm -f $(TARGET) *.o
