# Welcome
This repo is intended to get a working build setup for the samsung nx300 camera.
Right now I was not successfull and I am happy for any help.
This is used to document my progress so I don't lose it in case my machine breaks.


### Notes

Found here: https://lemmster.de/cross-compile-kernel-module-samsung-nx300-ubnut-14.04.html

Needs (even though thats 203, but the docs say 202 which I couldn't obtain) https://web.archive.org/web/20141027095500/https://sourcery.mentor.com/public/gnu_toolchain/arm-none-linux-gnueabi/arm-2009q1-203-arm-none-linux-gnueabi-i686-pc-linux-gnu.tar.bz2

(hail to web archive)


another one found here:

https://lemmster.de/cross-compile-kernel-module-samsung-nx300-ubnut-14.04.html

```markdown
# Extract nx300.zip and nested nx300.tar.gz
root@melanogaster:/tmp/# unzip nx300.zip && tar xfz nx300.tar.gz

# Install necessary packages
root@melanogaster:/tmp/# apt-get install gcc-arm-linux-gnueabi u-boot-tools libncurses5-dev

# Create symlinks to gcc-arm-linux-gnueabi binaries because Makefiles refer to arm-none-linux...
# See http://stackoverflow.com/a/13798214 for background info
root@melanogaster:/tmp/# for f in /usr/bin/arm-linux-gnueabi-*; do echo $f && BASE=`basename $f` && ln -s $f /usr/local/bin/${BASE/arm-linux/arm-none-linux}; done

root@melanogaster:/tmp/TIZEN/build# make nx300_config && make
[...]

root@melanogaster:/tmp/TIZEN/build# cd ../packages/linux
root@melanogaster:/tmp/TIZEN/packages/linux# make menuconfig 
## 1. Set ext2 to be compiled as module "<M>"
## 2. Set CONFIG_LOCALVERSION="+" to make the module's 'vermagic' (see modinfo /path/to/compiled/ext2.ko) match the nx300's in .config (thx to http://www.cnx-software.com/2012/09/11/building-kernel-modules-for-allwinner-a10-devices-android/)

root@melanogaster:/tmp/TIZEN/packages/linux# make && make modules
[...]

root@melanogaster:/tmp/TIZEN/packages/linux# find . -iname *.ko
./drivers/video/backlight/backlight.ko
./drivers/video/backlight/generic_bl.ko
./drivers/net/wireless/ath/ath.ko
./drivers/net/wireless/ath/ath6kl/ath6kl_sdio.ko
./drivers/usb/gadget/g_ffs.ko
./fs/ext2/ext2.ko

# Copy ext2.ko to nx300

```