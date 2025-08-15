#!/bin/sh -e

cd "/home/openuser/TIZEN/project/NX300/image/rootfs";. ../env.sh; fakeroot -i "/home/openuser/TIZEN/project/NX300/image/fakeroot.perm" -s "/home/openuser/TIZEN/project/NX300/image/fakeroot.perm" "$@"
