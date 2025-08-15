#!/bin/bash

sleep 3

while true; do
	st key push s1
	st key push s2
	st key release s1
	st key release s2
	sleep 1
done

