#!/bin/bash

source ~/.autotest.cfg

if ! source $AUTOTEST_HOME/bin/config
then
	exit 1
fi


########## set path #########
set_test_bin_path

while true
do
	_check_new_test_item.sh
	sleep 5
done
