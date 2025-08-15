#!/bin/bash

source ~/.autotest.cfg

if ! source $AUTOTEST_HOME/bin/config
then
	exit 1
fi


print_usage() {
	echo "is_target_name_available.sh <target name>" >&2
}

############### check root ###############
if [ $UID -ne 0 ]
then
	echo "_is_target_name_available.sh: This script needs root permission" >&2
	exit 1
fi

######## check args ###########
if [ $# -ne 1 ]
then
	print_usage
	exit 1
fi

##TODO multiple target
if [ "$1" != "$USB_NAME" ]
then
	echo "_is_target_name_available.sh: Target '$1' is not available" >&2
	exit 1
fi

exit 0
