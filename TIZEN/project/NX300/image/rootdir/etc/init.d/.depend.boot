TARGETS = mountkernfs.sh udev mountdevsubfs.sh bootlogd hostname.sh checkroot.sh mtab.sh module-init-tools samsung-console-init checkfs.sh mountall.sh mountall-bootclean.sh mountoverflowtmp mountnfs.sh procps udev-mtab mountnfs-bootclean.sh urandom bootmisc.sh stop-bootlogd-single
INTERACTIVE = udev checkroot.sh checkfs.sh
udev: mountkernfs.sh
mountdevsubfs.sh: mountkernfs.sh udev
bootlogd: mountdevsubfs.sh
hostname.sh: bootlogd
checkroot.sh: mountdevsubfs.sh hostname.sh bootlogd
mtab.sh: checkroot.sh
module-init-tools: checkroot.sh
samsung-console-init: udev checkroot.sh
checkfs.sh: checkroot.sh mtab.sh
mountall.sh: checkfs.sh
mountall-bootclean.sh: mountall.sh
mountoverflowtmp: mountall-bootclean.sh
mountnfs.sh: mountall.sh mountoverflowtmp
procps: bootlogd mountkernfs.sh mountall.sh mountoverflowtmp udev module-init-tools
udev-mtab: udev mountall.sh mountoverflowtmp
mountnfs-bootclean.sh: mountall.sh mountoverflowtmp mountnfs.sh
urandom: mountall.sh mountoverflowtmp mountnfs.sh mountnfs-bootclean.sh
bootmisc.sh: mountall.sh mountoverflowtmp mountnfs.sh mountnfs-bootclean.sh udev
stop-bootlogd-single: udev urandom mountall.sh mountoverflowtmp mountnfs.sh mountnfs-bootclean.sh hostname.sh mountall-bootclean.sh mtab.sh checkroot.sh bootmisc.sh checkfs.sh mountkernfs.sh mountdevsubfs.sh bootlogd procps udev-mtab module-init-tools samsung-console-init
