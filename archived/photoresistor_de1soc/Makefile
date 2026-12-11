QBIN ?= $(HOME)/intelFPGA_lite/18.1/quartus/bin
PROJ := photo_test

all: output_files/$(PROJ).sof

output_files/$(PROJ).sof: $(PROJ).bdf $(PROJ).qsf $(PROJ).sdc
	$(QBIN)/quartus_sh --flow compile $(PROJ)

# Device 2 on the DE1-SoC JTAG chain is the FPGA (device 1 is the HPS).
program: output_files/$(PROJ).sof
	$(QBIN)/quartus_pgm -m jtag -c 1 -o "p;output_files/$(PROJ).sof@2"

clean:
	rm -rf db incremental_db output_files *.qws

.PHONY: all program clean
