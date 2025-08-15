#!/bin/bash

#
# Copyright (c) 2011 Samsung Electronics Co., Ltd.
# All rights reserved.
#
# Contact: Ryuan Choi <ryuan.choi@samsung.com>
#

warning() {
    echo
    echo "    WARNING: If any change in headers and script-generated files, you"
    echo "             MUST build witout ""--partial"" option"
}
help() {
    echo "Usage $0 [options]"
    echo "  : build webkit-engine quickly by 1) skipping dependency scanning,"
    echo "    2) skipping debug package, 3) building without -g option."

    warning

    echo
    echo "Options:"
    echo "  --clean          : clean and exit"
    echo "  --partial        : build without clean"
    echo "  --debug          : make debug package with -g option"
    echo "  --webkit2        : build webkit2 in tizen-scripts/webkit2"
    echo "  --plugin-process : enable plugin process for webkit2"
    echo "  --pagescale      : experimental option to enable page scale"
    echo "  --profile        : build with adding profile code"
    echo "  --log            : build with adding log code"
    echo "  --skia           : build with skia backend instead of cairo"
    echo "  --minimum        : build without almost feature"
    echo "  --help           : show this help message and exit"
}

prepareIfNeeded() {
    if [ "$debian_directory" != "" ]
    then
        echo "   changing directory to $debian_directory"
        mv debian debian-for-webkit-efl
        mv $debian_directory  debian
    fi
    if [ $enable_profile -eq 1 ]
    then
        python tizen-scripts/profile_generator.py
    fi
    if [ $enable_log -eq 1 ]
    then
        python tizen-scripts/profile_generator.py log
    fi
}

restoreIfNeeded() {
    if [ "$debian_directory" != "" ]
    then
        mv debian $debian_directory
        mv debian-for-webkit-efl debian
    fi
    if [ $enable_profile -eq 1 ]
    then
        python tizen-scripts/profile_generator.py reset
    fi
    if [ $enable_log -eq 1 ]
    then
        python tizen-scripts/profile_generator.py log reset
    fi
}

clean() {
    echo "   cleaning..."
    rm -rf BuildFiles
}

fullbuild() {
    prepareIfNeeded

    time sbs -e "$deb_options dpkg-buildpackage -b"
    restoreIfNeeded
}

build() {
    echo "    $0 started incremental build...."
    warning
    prepareIfNeeded
    time sbs -e "$deb_options dpkg-buildpackage -b -nc"
    restoreIfNeeded
}

if [ -z "$(ls -l | grep 'tizen-scripts')" ]
then
   echo "Error: you should run this script in webkit repository"
   help
   exit;
fi

full_build=1
enable_debug=0
enable_log=0
enable_pagescale=0
enable_profile=0
enable_webkit2=0
debian_directory=""
deb_options="SKIP_SCANNING=1 "
while [ $# -gt 0 ]
do
    if [ "$1" = "--clean" ]
    then
       clean
       exit;
    fi
    if [ "$1" = "--full" ]
    then
        echo "This option is deprecated"
    fi
    if [ "$1" = "--partial" ]
    then
        full_build=0
    fi
    if [ "$1" = "--debug" ]
    then
        enable_debug=1
    fi
    if [ "$1" = "--webkit2" ]
    then
        enable_webkit2=1
        debian_directory="debian-for-webkit2-efl"
    fi
    if [ "$1" = "--plugin-process" ]
    then
        export TIZEN_WEBKIT_EXTRA_OPTIONS=$TIZEN_WEBKIT_EXTRA_OPTIONS" -DENABLE_PLUGIN_PROCESS=On"
    fi
    if [ "$1" = "--pagescale" ]
    then
        enable_pagescale=1
    fi
    if [ "$1" = "--profile" ]
    then
        enable_profile=1
        enable_log=0
        export TIZEN_WEBKIT_EXTRA_OPTIONS=$TIZEN_WEBKIT_EXTRA_OPTIONS" -DENABLE_TIZEN_PROFILE=1"
    fi
    if [ "$1" = "--log" ]
    then
        enable_log=1
        enable_profile=0
        export TIZEN_WEBKIT_EXTRA_OPTIONS=$TIZEN_WEBKIT_EXTRA_OPTIONS" -DENABLE_TIZEN_PROFILE=1"
    fi
    if [ "$1" = "--skia" ]
    then
        export TIZEN_WEBKIT_EXTRA_OPTIONS=$TIZEN_WEBKIT_EXTRA_OPTIONS" -DWTF_USE_SKIA=1"
    fi
    if [ "$1" = "--minimum" ]
    then
        export TIZEN_WEBKIT_EXTRA_OPTIONS=" -DENABLE_BLOB=Off -DENABLE_CHANNEL_MESSAGING=Off -DENABLE_DATALIST=Off -DENABLE_FILTERS=Off -DENABLE_FTPDIR=Off -DENABLE_FULLSCREEN_API=Off -DENABLE_GEOLOCATION=Off -DENABLE_ICONDATABASE=Off -DENABLE_INSPECTOR=Off -DENABLE_JAVASCRIPT_DEBUGGER=Off -DENABLE_MATHML=Off -DENABLE_METER_TAG=Off -DENABLE_NOTIFICATIONS=Off -DENABLE_PAGE_VISIBILITY_API=Off -DENABLE_PROGRESS_TAG=Off -DENABLE_SVG=Off -DENABLE_SVG_FONTS=Off -DENABLE_TOUCH_EVENTS=Off -DENABLE_VIDEO=Off -DENABLE_WEB_SOCKETS=Off -DENABLE_WEB_SOCKETS=Off -DENABLE_WORKERS=Off -DENABLE_3D_RENDERING=Off -DENABLE_WEB_AUDIO=Off -DENABLE_FILE_SYSTEM=Off -DENABLE_TIZEN_SUPPORT=Off -DENABLE_TIZEN_MM_PLAYER=Off -DENABLE_TIZEN_WEBKIT_EFL_DRT=Off -DENABLE_TIZEN_VIBRATION=Off -DENABLE_TIZEN_DBSPACE_PATh=Off"
    fi
    if [ "$1" = "--help" ]
    then
        help
        exit;
    fi
    shift
done

if [ $enable_debug -eq 0 ]
then
    if [ $enable_webkit2 -eq 1 ]
    then
        patch -p1 < tizen-scripts/build_webkit2_without_dbg_package.patch
    else
        patch -p1 < tizen-scripts/build_webkit_without_dbg_package.patch
    fi
    if [ $enable_pagescale -eq 1 ]
    then
        patch -p1 < tizen-scripts/patches/pagescale.patch
    fi
    deb_options="SKIP_SCANNING=1 DEB_CFLAGS_SET= DEB_CXXFLAGS_SET= DEB_FFLAGS_SET="
fi

if [ $full_build -eq 1 ]
then
    fullbuild
else
    build
fi

if [ $enable_debug -eq 0 ]
then
    if [ $enable_webkit2 -eq 1 ]
    then
        patch -p1 -R < tizen-scripts/build_webkit2_without_dbg_package.patch
    else
        patch -p1 -R < tizen-scripts/build_webkit_without_dbg_package.patch
    fi
    if [ $enable_pagescale -eq 1 ]
    then
        patch -p1 -R < tizen-scripts/patches/pagescale.patch
    fi
fi
