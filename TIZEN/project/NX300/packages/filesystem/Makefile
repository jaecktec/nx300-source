BINARY1 = fsck.exfat
BINARY2 = mkfs.exfat
BINARY3 = mkimg.exfat

KERNEL_BINARY1 = exfat_core.ko
KERNEL_BINARY2 = exfat_fs.ko

TARGET_LIB_DIR = /usr/lib
TARGET_INC_DIR = /usr/include/filesystem

FSTAB = fstab
TEST_APP = Test_app

all :	
	@cd app;$(MAKE) -s
	@cd module;$(MAKE) -s ARCH=arm
#	cc -I./include Test/new_api_test.c -o $(TEST_APP)

install :
	@install -D --mode=755 app/$(BINARY1) $(DESTDIR)/usr/bin/$(BINARY1)
	@install -D --mode=755 app/$(BINARY2) $(DESTDIR)/usr/bin/$(BINARY2)
	@install -D --mode=755 app/$(BINARY3) $(DESTDIR)/usr/bin/$(BINARY3)
	@install -D --mode=755 module/$(KERNEL_BINARY1) $(DESTDIR)/usr/lib/$(KERNEL_BINARY1)
	@install -D --mode=755 module/$(KERNEL_BINARY2) $(DESTDIR)/usr/lib/$(KERNEL_BINARY2)
	@install -D --mode=755 filesystem.pc $(DESTDIR)-dev$(TARGET_LIB_DIR)/pkgconfig/$(TARGET).pc
	@install -D --mode=755 include/exfat_ioctl.h $(DESTDIR)-dev$(TARGET_INC_DIR)/exfat_ioctl.h

clean :
	@cd app;$(MAKE) clean
	@cd module;$(MAKE) clean
	@rm -f -v $(TEST_APP)

	
