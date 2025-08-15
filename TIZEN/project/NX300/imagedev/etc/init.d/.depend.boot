TARGETS = mountkernfs.sh udev mountdevsubfs.sh bootlogd hostname.sh checkroot.sh mtab.sh checkfs.sh mountall.sh mountall-bootclean.sh mountoverflowtmp mountnfs.sh udev-mtab mountnfs-bootclean.sh urandom bootmisc.sh stop-bootlogd-single
INTERACTIVE = udev checkroot.sh checkfs.sh
udev: mountkernfs.sh
mountdevsubfs.sh: mountkernfs.sh udev
bootlogd: mountdevsubfs.sh
hostname.sh: bootlogd
checkroot.sh: mountdevsubfs.sh hostname.sh bootlogd
mtab.sh: checkroot.sh
checkfs.sh: checkroot.sh mtab.sh
mountall.sh: checkfs.sh
mountall-bootclean.sh: mountall.sh
mountoverflowtmp: mountall-bootclean.sh
mountnfs.sh: mountall.sh mountoverflowtmp
udev-mtab: udev mountall.sh mountoverflowtmp
mountnfs-bootclean.sh: mountall.sh mountoverflowtmp mountnfs.sh
urandom: mountall.sh mountoverflowtmp mountnfs.sh mountnfs-bootclean.sh
bootmisc.sh: mountall.sh mountoverflowtmp mountnfs.sh mountnfs-bootclean.sh udev
stop-bootlogd-single: udev urandom mountall.sh mountoverflowtmp mountnfs.sh mountnfs-bootclean.sh hostname.sh mountall-bootclean.sh mountkernfs.sh mountdevsubfs.sh bootmisc.sh checkroot.sh bootlogd checkfs.sh mtab.sh udev-mtab
