#!/bin/bash
set -e

# build default packages
EXCLUDE=("wpa_supplicant" "busybox" "webkit-efl" "libscl" "ise-engine-sunpinyin" "ise-engine-hangul" "alsa-scenario-files-0.0")
PACKAGES_DIR="./TIZEN/packages"

(cd TIZEN/build && make nx300_config)

for pkg in "$PACKAGES_DIR"/*; do
    pkg_name=$(basename "$pkg")
    # Skip excluded packages
    if [[ " ${EXCLUDE[@]} " =~ " $pkg_name " ]]; then
        continue
    fi
    if [[ -d "$pkg" ]]; then
        echo "Building package: $pkg_name"
        (cd TIZEN/build && make $pkg_name)
    fi
done

# Build BusyBox
(cd ./TIZEN/packages/busybox && make tizen1_defconfig && make)
Copy busybox to the image root directory
cp ./TIZEN/packages/busybox/busybox ./TIZEN/project/NX300/image/rootdir/bin/busybox
