#!/bin/bash

random_sleep()
{
	min_time="$1"
	random_time="$2"
	# sleep 0~5 sec by 0.5 sec.
	SLEEP_TIME=$[ ($RANDOM % $random_time) ]
	
	SLEEP_TIME=`expr $min_time \* 1000 + $SLEEP_TIME \* 500`
	usleep `expr $SLEEP_TIME \* 1000`
}

sleep 2

# change playback mode
# --------------------------------------------
st key click pb
random_sleep 1 4

next_action=$[ ($RANDOM % 4) ]

if [ $next_action = "1" ]; then
	st key jog ccw
	random_sleep 1 4
elif [ $next_action = "2" ]; then
	st key jog ccw
	st key jog ccw
	random_sleep 1 4
elif [ $next_action = "3" ]; then
	st key jog cw
	st key jog cw
	random_sleep 1 4
fi

st key click reset