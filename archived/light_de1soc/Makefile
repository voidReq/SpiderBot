QBIN ?= $(HOME)/intelFPGA_lite/18.1/quartus/bin
PROJ := soc_system

all: output_files/$(PROJ).sof

output_files/$(PROJ).sof: ghrd_top.v light_sensor.bdf $(PROJ).qsf soc_system/synthesis/soc_system.qip
	$(QBIN)/quartus_sh --flow compile $(PROJ)

# Device 2 on the DE1-SoC JTAG chain is the FPGA (device 1 is the HPS).
program: output_files/$(PROJ).sof
	$(QBIN)/quartus_pgm -m jtag -c 1 -o "p;output_files/$(PROJ).sof@2"

.PHONY: all program
