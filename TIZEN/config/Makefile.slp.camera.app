##
## Makefile.slp.camera.app
##
## History:
##    2012/05/30 - [Hyeog Man Kwon] created file
##
##

# Mandatory packages
SLP_PACKAGES += \
	com.samsung.usb-syspopup \
	fontconfig \
	fontconfig-config \
	libail-0 \
	libapp-checker-0 \
	libapp-checker-server-0 \
	libaul-1-executable \
	libappcore-common-0 \
	libappcore-efl-0 \
	libappsvc-0 \
	libasl \
	libfontconfig1 \
	libfontenc1 \
	libfreetype6 \
	libfribidi0 \
	libgconf-dbus \
	libglib2.0-0 \
	libglib2.0-data \
	libharfbuzz \
	libpango1.0 \
	libpango1.0-common \
	libpixman-1-0 \
	librua-0 \
	opengl-es \
	usb-setting-app \
	slp-shell-command

PRJ_NAME_LOWER := $(shell grep CONFIG_PROJECT .config | grep -v '^\# CONFIG_PROJECT' | sed -e 's/^CONFIG_PROJECT_//' -e 's/=y//' | tr [:upper:] [:lower:])

# Variant packages
SLP_PACKAGES += di-camera-app-$(PRJ_NAME_LOWER)
#SLP_PACKAGES += di-camera-app

ifeq ($(CONFIG_INSTALL_WIFI_APP),y)
SLP_PACKAGES += smart-wifi-app-$(PRJ_NAME_LOWER)
endif
