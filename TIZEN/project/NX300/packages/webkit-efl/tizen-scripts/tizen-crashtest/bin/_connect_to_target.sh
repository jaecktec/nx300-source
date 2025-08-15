#!/bin/bash

source ~/.autotest.cfg

if ! source $AUTOTEST_HOME/bin/config
then
	exit 1
fi


print_usage() {
	echo "_connect_to_target.sh <target_ip> ..." >&2
}

############### check root ###############
if [ $UID -ne 0 ]
then
	echo "_connect_to_target.sh: This script needs root permission" >&2
	exit 1
fi

################ check paramater #################
if [ $# -lt 1 ]
then
	print_usage
	exit 1
fi


if ! ssh $SSH_OPTION root@$*
then
	if [ $# -gt 1 ]
	then
		echo "_connect_to_target.sh: Failed: ssh $SSH_OPTION root@$*" >&2
	else
		echo "_connect_to_target.sh: ssh shell is closed with error($?)" >&2
	fi
	exit 1
fi

