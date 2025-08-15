#!/bin/sh
print_usage() {
	echo "error : emit_faketouch.sh $*" >&2
	echo "emit_faketouch.sh [ press | longpress | panning | zooming ]" >&2
	echo "" >&2
}

source /mnt/nfs/tools/config

SCREEN_WIDTH=480
SCREEN_HEIGHT=800
SCREEN_HEIGHT_OFFSET=200

if [ $# -ne 1 ]
then
	print_usage
	exit 1
fi


get_touch_dev() {
	DevEvtID="`grep mouse /proc/bus/input/devices`"
	DevEvtID=${DevEvtID##*mouse* event}
	DevEvtID=${DevEvtID%% *}
	echo "/dev/input/event$DevEvtID"
}

if [ $1 == "$FAKE_PRESS" ]
then
	PosX=`expr $RANDOM % $SCREEN_WIDTH`
	PosY=`expr \( $RANDOM % \( $SCREEN_HEIGHT - $SCREEN_HEIGHT_OFFSET \) \) + $SCREEN_HEIGHT_OFFSET`
	$AUTO_TEST_TOOL_BIN $FAKE_PRESS `get_touch_dev` $PosX $PosY
elif [ $1 == "$FAKE_LONGPRESS" ]
then
	PosX=`expr $RANDOM % $SCREEN_WIDTH`
	PosY=`expr \( $RANDOM % \( $SCREEN_HEIGHT - $SCREEN_HEIGHT_OFFSET \) \) + $SCREEN_HEIGHT_OFFSET`
	$AUTO_TEST_TOOL_BIN $FAKE_LONGPRESS `get_touch_dev` $PosX $PosY $FAKE_LONGPRESS_INTERVAL
elif [ $1 == "$FAKE_PANNING" ]
then
	PanArLen="`wc -l $PANAR_FILE`"
	PanArLen=${PanArLen%% *}
	SelectedPanAr=`expr \( $RANDOM % $PanArLen \) + 1`
	$AUTO_TEST_TOOL_BIN $FAKE_PANNING `get_touch_dev` `head -n $SelectedPanAr $PANAR_FILE | tail -n 1`
elif [ $1 == "$FAKE_ZOOMING" ]
then
	ZoomArLen="`wc -l $ZOOMAR_FILE`"
	ZoomArLen=${ZoomArLen%% *}
	SelectedZoomAr=`expr \( $RANDOM % $ZoomArLen \) + 1`
	$AUTO_TEST_TOOL_BIN $FAKE_ZOOMING `get_touch_dev` `head -n $SelectedZoomAr $ZOOMAR_FILE | tail -n 1`
else
	print_usage
	exit 1
fi



