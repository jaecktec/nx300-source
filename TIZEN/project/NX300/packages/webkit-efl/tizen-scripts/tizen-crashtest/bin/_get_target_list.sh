#!/bin/bash

source ~/.autotest.cfg

if ! source $AUTOTEST_HOME/bin/config
then
	exit 1
fi

#TODO multiple target
echo "$USB_NAME"
exit 0


