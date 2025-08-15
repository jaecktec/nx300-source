#!/bin/bash

# sleep 0~5 sec by 0.5 sec.
#SLEEP_TIME=$[ ($RANDOM % 11) ]
#SLEEP_TIME=`expr $SLEEP_TIME \* 500`

#echo "Sleep $SLEEP_TIME msec......................."
#usleep `expr $SLEEP_TIME \* 1000`

st key touch click 100 200
sleep 5

st key click ok

sleep 5

st key click reset