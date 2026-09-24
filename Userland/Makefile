include Makefile.inc

SAMPLE_DATA = 0001-sampleDataModule.bin

all: sampleCodeModule $(SAMPLE_DATA)

sampleCodeModule:
	$(MAKE) -C SampleCodeModule

$(SAMPLE_DATA):
	printf "This is sample data." > $(SAMPLE_DATA)
	dd if=/dev/zero bs=1 count=1 >> $(SAMPLE_DATA)

clean:
	$(MAKE) -C SampleCodeModule clean
	rm -rf *.bin

.PHONY: all sampleCodeModule clean