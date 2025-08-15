#!/bin/sh

while true; do
	echo 1 > /sys/devices/platform/leds-gpio/leds/af/brightness
	echo 1 > /sys/devices/platform/leds-gpio/leds/card/brightness
	sleep 1
	echo 0 > /sys/devices/platform/leds-gpio/leds/af/brightness
	echo 0 > /sys/devices/platform/leds-gpio/leds/card/brightness
	sleep 1
done

