
PACKAGE_NAME = $(shell basename $(shell pwd))

ifeq ($(BUILD_TOP),)
	BUILD_TOP  := $(shell pwd)
	SOURCE_TOP := $(BUILD_TOP)
else
	BUILD_TOP  := $(BUILD_TOP)/$(PACKAGE_NAME)
	SOURCE_TOP := $(PRODUCT_TOP)/packages/bootloader
endif
export BUILD_TOP
export SOURCE_TOP

include $(SOURCE_TOP)/Makefile.config

.PHONY: all clean rebuild t32 demo dev pnlbl 

pmu = "on"

crc32 = "off"

guard_page = "on"

all: make_ipl make_pnlbl make_dnloader

make_ipl:
	@echo ---------------------------------
	@echo build D4_IPL 
	@echo ---------------------------------
	@make -f $(SOURCE_TOP)/Makefile.ipl clean
	@make $(MAKE_JOBS) -f $(SOURCE_TOP)/Makefile.ipl
	
make_pnlbl:	
	@echo ---------------------------------
	@echo build D4_PNLBL
	@echo ---------------------------------
	@make -f $(SOURCE_TOP)/Makefile.pnlbl clean
	@make $(MAKE_JOBS) -f $(SOURCE_TOP)/Makefile.pnlbl pmu=$(pmu) crc32=$(crc32) guard_page=$(guard_page)
	
make_dnloader:	
	@echo ---------------------------------
	@echo build dnloader
	@echo ---------------------------------
	@make -f $(SOURCE_TOP)/Makefile.dnloader clean
	@make $(MAKE_JOBS) -f $(SOURCE_TOP)/Makefile.dnloader 
	
clean:
	@make -f $(SOURCE_TOP)/Makefile.ipl clean
	@make -f $(SOURCE_TOP)/Makefile.pnlbl clean
	@make -f $(SOURCE_TOP)/Makefile.dnloader clean
	@rm -f *.bin *.map *.elf
	
rebuild: all

t32:
	@make $(MAKE_JOBS) -f $(SOURCE_TOP)/Makefile.pnlbl rebuild T32=yes

demo:
	@make $(MAKE_JOBS) -f $(SOURCE_TOP)/Makefile.pnlbl rebuild DEMO=yes

dev:
	@make $(MAKE_JOBS) -f $(SOURCE_TOP)/Makefile.pnlbl rebuild DEV=yes

pnlbl:
	@make $(MAKE_JOBS) -f $(SOURCE_TOP)/Makefile.pnlbl rebuild
	
