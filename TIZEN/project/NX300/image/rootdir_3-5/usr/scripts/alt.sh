#!/bin/bash
# ALT test script

sleep 2

st key mode m
sleep 1

# single capture
# ----------------------------------------
for i in {1..5}
do
	st key push s1
	st key push s2
	st key release s2
	st key release s1
	sleep 2
done

sleep 10

# single capture with flash
# ----------------------------------------
for i in {1..5}
do
	st key push s1
	st key push s2
	st key release s2
	st key release s1
	sleep 2
done

sleep 10

# change continuous shot
st key click left
st key click right
st key click ok

# continuous capture
# ----------------------------------------
st key push s1
st key push s2
sleep 3
st key release s2
st key release s1


# sleep until file saving done
# ----------------------------------------
for i in {1..7}
do
	sleep 10
	st key click ev
done
sleep 10


# movie recording
# ----------------------------------------
st key click rec
sleep 10
st key click rec
sleep 5


# movie play
# ----------------------------------------
st key click pb
sleep 3	
st key click ok
sleep 15
st key click pb
sleep 5

# format and copy script
# ----------------------------------------
/usr/scripts/format.sh

cp /usr/scripts/alt.sh /sdcard/autoexec.sh

# reboot
# ----------------------------------------
reboot -f

