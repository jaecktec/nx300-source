#!/bin/sh

killall fw_led_blink.sh

echo 0 > /sys/devices/platform/leds-gpio/leds/af/brightness
echo 0 > /sys/devices/platform/leds-gpio/leds/card/brightness
sleep 1

