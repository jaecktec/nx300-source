#!/bin/sh

source /mnt/nfs/tools/config

vconftool set -t int db/MainLCD/Backlight/Normal 60000
vconftool set -t int db/crashsetting/send 0
vconftool set -t int db/browser/autotest/load_end 0 -g 5000
vconftool set -t int db/browser/autotest/load_start 0 -g 5000
vconftool set -t int db/browser/autotest/loading 0 -g 5000
vconftool set -t int db/browser/autotest/isEnabled 1 -g 5000
change-booting-mode.sh --update
cp $AUTO_TEST_TOOL_BIN /usr/bin
pgrep -x browser | xargs kill -9 &> "/dev/null"
