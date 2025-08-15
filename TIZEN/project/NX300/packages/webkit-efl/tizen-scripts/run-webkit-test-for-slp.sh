#!/bin/bash

#This script runs Layoute Test of WebKit.
#Author : Gyuyoung Kim(gyuyoung.kim@samsung.com)

sbs -A i386 -e Tools/Scripts/build-webkit --efl --release --shared-core --indexed-database --file-system --workers --shared-workers --video --netscape-plugin --blob
sbs -A i386 -e Tools/Scripts/run-webkit-tests --efl --Release --no-http --pixel-tests
