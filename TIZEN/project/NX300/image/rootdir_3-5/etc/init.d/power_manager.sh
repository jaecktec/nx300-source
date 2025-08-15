#!/bin/sh

vconftool set -t int memory/pwrmgr/state 0 -i
vconftool set -t int memory/pwrmgr/normal_timeout 15 -i
vconftool set -t int memory/pwrmgr/lcdoff_timeout 15 -i
vconftool set -t int memory/pwrmgr/sleep_timeout 15 -i
vconftool set -t int memory/pwrmgr/pwroff_en 1 -i

#pmctrl start

#if [ ! -e /opt/etc/.hib_capturing ]; then
#	/usr/bin/pmctrl start
#fi
