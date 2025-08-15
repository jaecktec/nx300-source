##
## build/Makefile
##
## History:
##    2011/05/02 - [Jeon, Seungchul] created file
##
## Copyright (C) 2008-2009, Samsung Elec. Co. LTD
##
## All rights reserved. No Part of this file may be reproduced, stored
## in a retrieval system, or transmitted, in any form, or by any means,
## electronic, mechanical, photocopying, recording, or otherwise,
## without the prior consent of Samsung Elec. Co. LTD
##

.PHONY : all clean kernel bootloader image ubi cleanpkg cleanimg firmware fw

BUILD_TOP	 := $(shell pwd)
export BUILD_TOP

PRODUCT_TOP	  = $(shell realpath $(BUILD_TOP)/..)
export PRODUCT_TOP

GLOBAL_DOT_CONFIG = $(BUILD_TOP)/.config

ifneq ($(wildcard $(GLOBAL_DOT_CONFIG)),)
include $(GLOBAL_DOT_CONFIG)
endif

KERNEL_TOP	  = $(PRODUCT_TOP)/packages/linux
KERNEL_DOT_CONFIG = $(KERNEL_TOP)/.config
TARGET_TOP	  = ~/sbs/target-armel
TARGET_INC	  = $(TARGET_TOP)/usr/include
TARGET_BSP_PATH   = $(PRODUCT_TOP)/build/config/sbs
BINARY_PATH	= $(BUILD_TOP)/binary
UBIFS_IMG     	 := $(BINARY_PATH)/platform.img
ROOTFS_PATH      := ../image
VERSION_INFO_FILE := $(shell realpath $(ROOTFS_PATH)/rootfs/etc/version.info)

TARGET_BSP    	 := "slp-"$(shell grep CONFIG_PROJECT $(BUILD_TOP)/.config | \
		     grep -v '\# CONFIG_PROJECT' | sed -e s/^CONFIG_PROJECT_// | sed -e s/=y// | tr [:upper:] [:lower:])
PROJECT_NAME	:= $(shell grep CONFIG_PROJECT $(BUILD_TOP)/.config | \
                     grep -v '\# CONFIG_PROJECT' | sed -e s/^CONFIG_PROJECT_// | sed -e s/=y// | tr [:upper:] [:lower:])

MAKE_JOBS	 := -j $(shell cat /proc/cpuinfo | grep processor | wc -l)
MAKE		  = make $(MAKE_JOBS)
ROOTFS_CMD	  = sbs --board-path $(TARGET_BSP_PATH) -B $(TARGET_BSP) -i SLPCAM-`date +%Y%m%d`
UBIFS_CMD 	  = sbs --board-path $(TARGET_BSP_PATH) -B $(TARGET_BSP) -ui SLPCAM-`date +%Y%m%d`
INSTALL_PKG_CMD  := sbs --board-path $(TARGET_BSP_PATH) -B $(TARGET_BSP) -pi 

export MAKE_JOBS

PACKAGE_DIRS	:= $(shell find -L $(PRODUCT_TOP)/packages -mindepth 1 -maxdepth 1 -type d -exec basename {} \;)
PACKAGE_NAME	:= $(patsubst bootloader, , $(PACKAGE_DIRS))
PACKAGE_NAME	:= $(patsubst linux-3.5, , $(PACKAGE_NAME))
PACKAGE_NAME	:= $(patsubst initramfs_images, , $(PACKAGE_NAME))
PACKAGES 	:= $(patsubst %,$(PRODUCT_TOP)/packages/%,$(PACKAGE_NAME))

-include $(PRODUCT_TOP)/config/Makefile.slp

PACKAGES_INSTALL_LIST = ./packages.list
IMAGE_REMOVE_FILES =	$(ROOTFS_PATH)/rootdir/var/log/* \
			$(ROOTFS_PATH)/rootdir/installed_file_list \
			$(ROOTFS_PATH)/rootdir/*.log \
			$(ROOTFS_PATH)/rootdir/var/lib/dpkg/available-old \
			$(ROOTFS_PATH)/rootdir/var/lib/dpkg/status-old \
			$(ROOTFS_PATH)/rootdir/var/lib/apt/lists/10.220.232.93* \
			$(ROOTFS_PATH)/rootdir/opt/var/lib/apt/lists/10.220.232.93*

FIRMWARE_IN_FILES =	$(BINARY_PATH)/bootloader/D4_IPL.bin \
			$(BINARY_PATH)/bootloader/D4_PNLBL.bin \
			$(BINARY_PATH)/bootloader/dnloader.bin \
			$(BINARY_PATH)/rom.txt \
			$(BINARY_PATH)/xImage \
		 	$(BINARY_PATH)/uImage \
			$(BINARY_PATH)/platform.img \
			$(BINARY_PATH)/vImage 

ifneq ($(PROJECT_NAME),)
FIRMWARE_FILENAME = 	"$(PROJECT_NAME).bin"
else
FIRMWARE_FILENAME = 	"slp.bin"
endif

all:
	#$(MAKE) bootloader
	#$(MAKE) kernel
	make image

baseimage: $(GLOBAL_DOT_CONFIG)
	@$(RM) -rf *.log *.list "$(UBIFS_IMG)" $(ROOTFS_PATH)
	@mkdir -p $(ROOTFS_PATH)
	@echo $(SLP_PACKAGES) > $(PACKAGES_INSTALL_LIST)
	@$(ROOTFS_CMD) -p `realpath $(ROOTFS_PATH)`
	@$(RM) -rf $(IMAGE_REMOVE_FILES)
	@(cd $(ROOTFS_PATH) && find . -type d -empty -exec touch {}/.gitignore \; )
	@chmod ugo+x $(ROOTFS_PATH)/rootfs/etc/init.d/rcS
#	@make -f ./Makefile cleanimg

image: $(GLOBAL_DOT_CONFIG)
	@make cleanimg
	@if [ ! -e $(ROOTFS_PATH) ]; then \
#		read -p "Do you wish to make image from package server? [Y/n] " yn; \
#		case $$yn in \
#			[Yy]* ) make -f ./Makefile baseimage; break;; \
#			[Nn]* ) exit;; \
#			* ) make -f ./Makefile baseimage; break;; \
#		esac; \
		make -f ./Makefile baseimage; \
	fi
	@$(RM) -rf *.log *.list "$(UBIFS_IMG)"
	@mkdir -p $(ROOTFS_PATH)
	@echo $(SLP_PACKAGES) > $(PACKAGES_INSTALL_LIST)
	@chmod ugo+x $(ROOTFS_PATH)/rootfs/etc/init.d/rcS
	@if [ -e $(ROOTFS_PATH)/rootfs/usr/bin/fc-cache ]; then \
		echo "Create font-cache..."; \
		rm -rf $(ROOTFS_PATH)/rootfs/var/cache/fontconfig/*; \
		rm -rf $(ROOTFS_PATH)/rootfs/opt/var/cache/fontconfig; \
		mkdir -p $(ROOTFS_PATH)/rootfs/opt/var/cache/fontconfig; \
		./rootfs.sh fc-cache -f -v /usr/share/fonts; \
		mv -f $(ROOTFS_PATH)/rootfs/var/cache/fontconfig/* $(ROOTFS_PATH)/rootfs/opt/var/cache/fontconfig/; \
	fi
	@echo "`cd $(ROOTFS_PATH) && git log -1`" > "$(ROOTFS_PATH)/rootfs/etc/git.info"
	@$(UBIFS_CMD) -p `realpath $(ROOTFS_PATH)`
	@mv platform.img $(UBIFS_IMG)
#	@make -f ./Makefile cleanimg


firmware: $(GLOBAL_DOT_CONFIG)
	@mkdir -p $(BINARY_PATH)/firmware
	@cp -rf fw_generator $(BINARY_PATH)/firmware 
	@for file in $(FIRMWARE_IN_FILES); do \
		if [ ! -e $$file ]; then \
			echo "Cannot make firmware: "; \
			echo "$$file doesn't exist!"; \
			exit 1; \
		fi; \
		cp -rf $$file $(BINARY_PATH)/firmware; \
	done
	@if [ -e $(BINARY_PATH)/pcache.list ]; then \
		cp -rf $(BINARY_PATH)/pcache.list $(BINARY_PATH)/firmware; \
	fi
	@cd $(BINARY_PATH)/firmware; \
	chmod u+x fw_generator; \
	./fw_generator $(VERSION_INFO_FILE); \

bootloader: $(GLOBAL_DOT_CONFIG)
	@rm -rf $(BINARY_PATH)/bootloader
	@mkdir -p bootloader
ifneq ($(CONFIG_PROJECT_GALAXYNX),y)	
	@cp -f $(PRODUCT_TOP)/packages/bootloader/Makefile bootloader
	@make -C bootloader prj=$(PROJECT_NAME) 2>&1 | tee $(BUILD_TOP)/make.log
	@mv bootloader $(BINARY_PATH)	
else
	@cp -f $(PRODUCT_TOP)/packages/bootloader_gu/Makefile bootloader
	@make -C bootloader prj=$(PROJECT_NAME) 2>&1 | tee $(BUILD_TOP)/make.log
	@mv bootloader $(BINARY_PATH)
endif

kernelconfig: $(GLOBAL_DOT_CONFIG)
	@if [ "`grep "CONFIG_KERNEL_DRIME4_DEFCONFIG=y" .config`" ]; then \
		kernel_config_file="drime4_defconfig"; \
	fi; \
	if [ "`grep "CONFIG_KERNEL_DRIME4_NX2000_DEFCONFIG=y" .config`" ]; then \
		kernel_config_file="drime4_nx2000_defconfig"; \
	fi; \
	if [ "`grep "CONFIG_KERNEL_DRIME4_MINIF1_DEFCONFIG=y" .config`" ]; then \
		kernel_config_file="drime4_minif1_defconfig"; \
	fi; \
	if [ "`grep "CONFIG_KERNEL_DRIME4_RAMFS_DEFCONFIG=y" .config`" ]; then \
		kernel_config_file="drime4_ramfs_defconfig"; \
	fi; \
	if [ "`grep "CONFIG_KERNEL_DRIME4_GALAXYNX_DEFCONFIG=y" .config`" ]; then \
		kernel_config_file="drime4_galaxynx_defconfig"; \
	fi; \
	$(MAKE) -C $(KERNEL_TOP) ARCH=arm $$kernel_config_file
	@cd $(KERNEL_TOP); \
	#git checkout HEAD firmware/ath6k/AR6003/hw2.1.1

kernel_modules:
	$(MAKE) $(MAKE_JOBS) -C $(KERNEL_TOP) ARCH=arm CROSS_COMPILE=arm-none-linux-gnueabi- modules 2>&1 || exit 1
ifeq ($(CONFIG_PROJECT_GALAXYNX),)
	cp -f $(KERNEL_TOP)/drivers/net/wireless/ath/ath.ko ../image/rootfs/lib/modules
	cp -f $(KERNEL_TOP)/drivers/net/wireless/ath/ath6kl/ath6kl_sdio.ko ../image/rootfs/lib/modules
	cp -f $(KERNEL_TOP)/net/wireless_ath/cfg80211.ko ../image/rootfs/lib/modules
endif
	#cp -f $(KERNEL_TOP)/drivers/mmc/host/dw_mmc_sdcard-pltfm.ko ../image/rootfs/usr/lib
	
kernel: $(KERNEL_DOT_CONFIG)
	@$(MAKE) $(MAKE_JOBS) -C $(KERNEL_TOP) ARCH=arm CROSS_COMPILE=arm-none-linux-gnueabi- uImage 2>&1 || exit 1
	@cp -f $(KERNEL_TOP)/arch/arm/boot/uImage $(BINARY_PATH)
	@cp -f $(KERNEL_TOP)/arch/arm/boot/zImage $(BINARY_PATH)
	@cp -f $(KERNEL_TOP)/vmlinux $(BINARY_PATH) 
	@if [ -e $(KERNEL_TOP)/System.map ]; then \
		cp -f $(KERNEL_TOP)/System.map $(BINARY_PATH); \
	fi
	@make filesystem
	@make kernel_modules
	@cp -f $(BINARY_PATH)/vmlinux $(KERNEL_TOP)


ximage:
	@$(RM) -rf $(BINARY_PATH)/xImage
	@$(MAKE) -C $(KERNEL_TOP) clean
	@$(MAKE) -C $(KERNEL_TOP) ARCH=arm drime4_ximage_defconfig
	(cd ../packages/initramfs_images; chmod u+x make_initramfs.sh; sudo ./make_initramfs.sh xImage)
	@$(MAKE) $(MAKE_JOBS) -C $(KERNEL_TOP) ARCH=arm CROSS_COMPILE=arm-none-linux-gnueabi- uImage 2>&1 | tee $(BUILD_TOP)/make.log
	@cp -f $(KERNEL_TOP)/arch/arm/boot/uImage $(BINARY_PATH)/xImage

ximage_gu:
	@$(RM) -rf $(BINARY_PATH)/xImage
	@$(MAKE) -C $(KERNEL_TOP) clean
	@$(MAKE) -C $(KERNEL_TOP) ARCH=arm drime4_ximage_gu_defconfig
	(cd ../packages/initramfs_images; chmod u+x make_initramfs.sh; sudo ./make_initramfs.sh xImage_gu)
	@$(MAKE) $(MAKE_JOBS) -C $(KERNEL_TOP) ARCH=arm CROSS_COMPILE=arm-none-linux-gnueabi- uImage 2>&1 | tee $(BUILD_TOP)/make.log
	@cp -f $(KERNEL_TOP)/arch/arm/boot/uImage $(BINARY_PATH)/xImage

vimage:
	@$(RM) -rf $(BINARY_PATH)/vImage
	@$(MAKE) -C $(KERNEL_TOP) clean
	@$(MAKE) -C $(KERNEL_TOP) ARCH=arm drime4_ximage_defconfig
	(cd ../packages/initramfs_images; chmod u+x make_initramfs.sh; sudo ./make_initramfs.sh vImage $(FIRMWARE_FILENAME))
	@$(MAKE) $(MAKE_JOBS) -C $(KERNEL_TOP) ARCH=arm CROSS_COMPILE=arm-none-linux-gnueabi- uImage 2>&1 | tee $(BUILD_TOP)/make.log
	@cp -f $(KERNEL_TOP)/arch/arm/boot/uImage $(BINARY_PATH)/vImage
	@$(MAKE) -C $(KERNEL_TOP) clean

vimage_gu:
	@$(RM) -rf $(BINARY_PATH)/vImage
	@$(MAKE) -C $(KERNEL_TOP) clean
	@$(MAKE) -C $(KERNEL_TOP) ARCH=arm drime4_ximage_gu_defconfig
	(cd ../packages/initramfs_images; chmod u+x make_initramfs.sh; sudo ./make_initramfs.sh vImage_gu $(FIRMWARE_FILENAME))
	@$(MAKE) $(MAKE_JOBS) -C $(KERNEL_TOP) ARCH=arm CROSS_COMPILE=arm-none-linux-gnueabi- uImage 2>&1 | tee $(BUILD_TOP)/make.log
	@cp -f $(KERNEL_TOP)/arch/arm/boot/uImage $(BINARY_PATH)/vImage
	@$(MAKE) -C $(KERNEL_TOP) clean

cleankernel:
	#$(RM) -rf uImage zImage
	@if [ -e $(KERNEL_TOP) ]; then \
		$(MAKE) $(MAKE_JOBS) -C $(KERNEL_TOP) clean; \
	fi
	
packages: $(GLOBAL_DOT_CONFIG)
	@for pkg in $(PACKAGES); do \
		cd $$pkg; \
		$(RM) -rf $$pkg/debian/files; \
		sbs -b 2>&1 | tee $(BUILD_TOP)/make.log; \
		base="`dirname $$pkg`"; \
		pkg_name="`basename $$pkg`"; \
		debs="`grep "^Package:" $$pkg/debian/control | sed -e s/Package://`"; \
		cfg="`cat $$pkg/debian/changelog | head -1 | cut -f 1 -d " "`"; \
		mv -f $$base/$$cfg*.changes $(BUILD_TOP) 2> /dev/null; \
		for deb in $$debs; do \
	    		mv -f `echo $$base/$$deb\_*.deb | sed -e 's/\r//'` $(BUILD_TOP) 2> /dev/null; \
			if [ $$? -ne 0 ]; then \
				exit 1; \
			fi; \
	    	done; \
		if [ -e "$(ROOTFS_PATH)" ]; then \
			pkgnames="`cat $$pkg/debian/files | cut -f 1 -d " " | egrep -v '\-dbg|\-dev'`"; \
			for pkg in $$pkgnames; do \
				$(INSTALL_PKG_CMD) $$pkg -p `realpath $(ROOTFS_PATH)`; \
			done; \
		fi; \
	done

$(PACKAGE_NAME): $(GLOBAL_DOT_CONFIG) 
	@full_path="$(PRODUCT_TOP)/packages/$@"; \
	if [ -e $$full_path ]; then \
		cd $$full_path; \
		$(RM) -rf $$full_path/debian/files; \
		make clean; \
		sbs -b 2>&1 | tee $(BUILD_TOP)/make.log; \
		base="`dirname $$full_path`"; \
		pkg_name="`basename $$full_path`"; \
		debs="`grep "^Package:" $$base/$$pkg_name/debian/control | sed -e s/Package://`"; \
		cfg="`cat $$base/$$pkg_name/debian/changelog | head -1 | cut -f 1 -d " "`"; \
		mv -f $$base/$$cfg*.changes $(BUILD_TOP) 2> /dev/null; \
		for deb in $$debs; do \
	    		mv -f `echo $$base/$$deb\_*.deb | sed -e 's/\r//'` $(BUILD_TOP) 2> /dev/null; \
			if [ $$? -ne 0 ]; then \
				exit 1; \
			fi; \
	    	done; \
	fi;\
	cd $(PRODUCT_TOP)/build; \
	project_config="`grep CONFIG_PROJECT .config | grep -v '^\# CONFIG_PROJECT' | sed -e 's/^CONFIG_PROJECT_//' -e 's/=y//' | tr [:upper:] [:lower:]`_config"; \
	target_image_dir="$(ROOTFS_PATH)"; \
	pkgnames="`cat $(PRODUCT_TOP)/packages/$@/debian/files | cut -f 1 -d " " | egrep -v '\-dbg|\-dev'`"; \
	target_image_dir_real="`realpath $$target_image_dir`"; \
	for pkg in $$pkgnames; do \
		$(INSTALL_PKG_CMD) $$pkg -p $$target_image_dir_real; \
		done; \
	pkgnames="`cat $(PRODUCT_TOP)/packages/$@/debian/files | cut -f 1 -d " "`"; \
	target_image_dir_real="`realpath $$target_image_dir`"dev; \
	if [ -e $$target_image_dir_real ]; then \
		for pkg in $$pkgnames; do \
			sbs -et dpkg -i $$pkg; \
		done; \
	fi; \
	


clean: cleanconfig cleankernel cleanpkg cleanimg
	@$(RM) -rf *.log *.list
	@$(RM) -rf .gitrepo
	@$(RM) -rf firmware
	@$(RM) -f platform.img System.map 
	
cleanpkg:
	$(RM) -rf *.deb *.changes *.dsc *.gz *.upload
	
cleanimg:
	@if [ -e $(ROOTFS_PATH) ]; then \
		$(RM) -rf $(ROOTFS_PATH)/*.perm $(ROOTFS_PATH)/*.sh $(ROOTFS_PATH)/*.img $(ROOTFS_PATH)/*.ubifs $(ROOTFS_PATH)/*.conf; \
	fi
	@$(RM) -rf $(ROOTFS_PATH)/rootfs/var/lib/dpkg/info/*.md5sums
	@$(RM) -rf $(ROOTFS_PATH)/rootfs/var/lib/dpkg/info/*.list
	@$(RM) -rf $(ROOTFS_PATH)/rootfs/var/lib/dpkg/info/*.conffiles
	@$(RM) -rf $(ROOTFS_PATH)/rootfs/var/lib/dpkg/info/*.postinst
	@$(RM) -rf $(ROOTFS_PATH)/rootfs/var/lib/dpkg/info/*.postrm
	@$(RM) -rf $(ROOTFS_PATH)/rootfs/var/lib/dpkg/info/*.shlibs
	
###############################################################################
# Kconfig			!! PLEASE DO NOT TOUCH THIS !!
###############################################################################

$(GLOBAL_DOT_CONFIG):
	@echo "System not configured!"
	@echo "Please run 'make menuconfig' or 'make <config file>'"
	@echo "`ls config | grep config`"
	@exit 1

$(PRODUCT_TOP)/kconfig/config/conf: $(PRODUCT_TOP)/kconfig/config/Makefile
	$(MAKE) -C $(PRODUCT_TOP)/kconfig/config conf

$(PRODUCT_TOP)/kconfig/config/mconf: $(PRODUCT_TOP)/kconfig/config/Makefile
	$(MAKE) -C $(PRODUCT_TOP)/kconfig/config ncurses conf mconf

config: $(PRODUCT_TOP)/kconfig/config/conf $(PRODUCT_TOP)/config/slp.config.in
	@$(PRODUCT_TOP)/kconfig/config/conf $(PRODUCT_TOP)/config/slp.config.in

menuconfig: $(PRODUCT_TOP)/kconfig/config/mconf $(PRODUCT_TOP)/config/slp.config.in
	@$(PRODUCT_TOP)/kconfig/config/mconf $(PRODUCT_TOP)/config/slp.config.in
	@cp -f config.h pconfig.h
	@cp -f config.h $(TARGET_INC)/pconfig.h
	make kernelconfig

oldconfig: $(PRODUCT_TOP)/kconfig/config/mconf $(PRODUCT_TOP)/config/slp.config.in
	@$(PRODUCT_TOP)/kconfig/config/conf -o $(PRODUCT_TOP)/config/slp.config.in
	cp -f config.h pconfig.h
	cp -f config.h $(TARGET_INC)/pconfig.h
	make kernelconfig

defconfig: $(PRODUCT_TOP)/kconfig/config/mconf $(PRODUCT_TOP)/config/slp.config.in
	cp -f config/defconfig .config
	@$(PRODUCT_TOP)/kconfig/config/conf -D config/defconfig $(PRODUCT_TOP)/config/slp.config.in
	cp -f config.h pconfig.h
	cp -f config.h $(TARGET_INC)/pconfig.h
	make kernelconfig

%_config: config/%_config $(PRODUCT_TOP)/kconfig/config/conf $(PRODUCT_TOP)/config/slp.config.in
	@cp -f $< .config
	@$(PRODUCT_TOP)/kconfig/config/conf -D $< $(PRODUCT_TOP)/config/slp.config.in
	@cp -f config.h pconfig.h
	@project_config="`grep CONFIG_PROJECT .config | grep -v '^\# CONFIG_PROJECT' | sed -e 's/^CONFIG_PROJECT_//' -e 's/=y//' | tr [:upper:] [:lower:]`_config"; \
	for pkg in $(PACKAGES); do \
		if [ -e $$pkg/config/$$project_config ]; then \
			cd $$pkg; \
			make $$project_config; \
		fi \
	done
	@project_name="`echo $@ | sed -e 's/_config//' | tr [:lower:] [:upper:]`"; \
	rm binary; \
	ln -fs $(PRODUCT_TOP)/project/$$project_name/binary binary; \
	cd $(PRODUCT_TOP); \
	rm image; \
	ln -fs $(PRODUCT_TOP)/project/$$project_name/image image; \
	if [ ! -L $(PRODUCT_TOP)/packages ]; then \
		mv $(PRODUCT_TOP)/packages $(PRODUCT_TOP)/packages_main; \
	fi; \
	rm packages; \
	if [ -e $(PRODUCT_TOP)/project/$$project_name/packages ]; then \
		ln -fs $(PRODUCT_TOP)/project/$$project_name/packages packages; \
	else \
		ln -fs $(PRODUCT_TOP)/packages_main packages; \
	fi; \
	cd ~/sbs; \
	if [ -L "target-armel.org" ]; then \
		rm target-armel.org; \
		sbs --reset; \
	fi; \
	if [ ! -L "target-armel" ]; then \
		rm -rf target-armel.org; \
		mv target-armel target-armel.org; \
	fi; \
	rm target-armel; \
	if [ -e $(PRODUCT_TOP)/project/$$project_name/imagedev ]; then \
		ln -fs $(PRODUCT_TOP)/project/$$project_name/imagedev target-armel; \
	else \
		ln -fs target-armel.org target-armel; \
		if [ ! -L "$(HOME)/sbs/target-armel.org/etc/apt/sources.list" ]; then \
			cp ~/sbs/target-armel/etc/apt/sources.list ~/sbs/target-armel/etc/apt/org.sources.list; \
		fi; \
		rm ~/sbs/target-armel/etc/apt/sources.list; \
		if [ -e $(PRODUCT_TOP)/project/$$project_name/source_list ]; then \
			ln -fs $(PRODUCT_TOP)/project/$$project_name/source_list/sources.list ~/sbs/target-armel/etc/apt/sources.list; \
		else \
			ln -fs ~/sbs/target-armel/etc/apt/org.sources.list ~/sbs/target-armel/etc/apt/sources.list; \
		fi; \
	fi
	@cd $(PRODUCT_TOP)/packages; \
	rm linux; \
	ln -fs linux-3.5 linux

	@if [ -e $(PRODUCT_TOP)/packages/linux ]; then \
		make kernelconfig; \
	fi



updateconfig: $(PRODUCT_TOP)/kconfig/config/conf $(PRODUCT_TOP)/config/slp.config.in
	@$(PRODUCT_TOP)/kconfig/config/conf -D config/defconfig $(PRODUCT_TOP)/config/slp.config.in
	@cp -f config.h pconfig.h
	@cp -f config.h $(TARGET_INC)/pconfig.h
	make kernelconfig

savedefconfig: .config
	@cp -f .config config/defconfig

cleanconfig: cleankernel
	@if [ -f $(PRODUCT_TOP)/kconfig/config/Makefile ]; then \
		make -C $(PRODUCT_TOP)/kconfig/config clean; \
	fi
	@$(RM) $(PRODUCT_TOP)/kconfig/split-include
	@$(RM) -rf .tmpconfig* *.tab.c *.tab.h *.yy.c .config* config.h pconfig.h .limit.in 
