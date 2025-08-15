#! /bin/sh
startx
sleep 1

di-camera-app
sleep 1

vconftool set -t int memory/Battery/Capacity 3

