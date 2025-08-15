#!/bin/bash

sleep 3

while true; do
	st key mode smart
	sleep 10

	st key mode wi-fi
	sleep 5
	
	st key click down
	sleep 5
	
	st key click ok
	sleep 10
	
	st key click ok
	sleep 25
done