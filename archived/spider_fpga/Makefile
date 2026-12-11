QBIN ?= $(HOME)/intelFPGA_lite/18.1/quartus/bin
PROJ := DE10_NANO_SPIDER

# Copy output_files/soc_system.rbf to the spider's microSD card (sonar sheet steps 11-13).
all: output_files/soc_system.rbf

output_files/$(PROJ).sof: $(PROJ).v light_sensor.bdf $(PROJ).qsf soc_system/synthesis/soc_system.qip
	$(QBIN)/quartus_sh --flow compile $(PROJ)

output_files/soc_system.rbf: output_files/$(PROJ).sof
	$(QBIN)/quartus_cpf -c $< $@ -o bitstream_compression=on

.PHONY: all
