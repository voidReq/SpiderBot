QBIN ?= $(HOME)/intelFPGA_lite/18.1/quartus/bin
PROJ := DE10_NANO_SPIDER

# Copy output_files/soc_system.rbf to the spider's microSD card.
all: output_files/soc_system.rbf

output_files/$(PROJ).sof: $(PROJ).v $(PROJ).qsf soc_system/synthesis/soc_system.qip
	$(QBIN)/quartus_sh --flow compile $(PROJ)

soc_system/synthesis/soc_system.qip: soc_system.qsys
	$(QBIN)/../sopc_builder/bin/qsys-generate $< --synthesis=VERILOG --output-directory=soc_system

output_files/soc_system.rbf: output_files/$(PROJ).sof
	$(QBIN)/quartus_cpf -c $< $@ -o bitstream_compression=on

.PHONY: all
