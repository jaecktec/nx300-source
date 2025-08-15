#!/bin/bash

source ~/.autotest.cfg

if ! source $AUTOTEST_HOME/bin/config
then
	exit 1
fi


print_usage() {
	echo "_get_target_ip_of_target.sh <target name>" >&2
}

############### check root ###############
if [ $UID -ne 0 ]
then
	echo "_get_target_ip_of_target.sh: This script needs root permission" >&2
	exit 1
fi

###### check args #########
if [ $# -ne 1 ]
then
	print_usage
	exit 1
fi


if ! _is_target_name_available.sh $1 > "/dev/null"
then
	exit 1
fi

##TODO multiple target
echo "$TARGET_IP"

