#!/bin/sh -e

cd "/home/openuser/TIZEN/build";. /home/openuser/TIZEN/project/NX300/image/env.sh; sb2 -R -f "-i/home/openuser/TIZEN/project/NX300/image/fakeroot.perm -s/home/openuser/TIZEN/project/NX300/image/fakeroot.perm" -t "sbs-_home_openuser_TIZEN_project_NX300_image" -e -- "$@"
