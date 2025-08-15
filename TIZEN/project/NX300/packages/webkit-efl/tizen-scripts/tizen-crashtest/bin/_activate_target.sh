#!/bin/bash

source ~/.autotest.cfg

if ! source $AUTOTEST_HOME/bin/config
then
	exit 1
fi

print_usage() {
	echo "_activate_target.sh <target name>" >&2
}

############### check root ###############
if [ $UID -ne 0 ]
then
	echo "_activate_target.sh: This script needs root permission" >&2
	exit 1
fi


######## check args ###########
if [ $# -ne 1 ]
then
	print_usage
	exit 1
fi


if ! _is_target_name_available.sh $1
then
	exit 1
fi

HostIp="`_get_host_ip_of_target.sh $1`"
if [ -z "$HostIp" ]
then
	echo "_activate_target.sh: Host ip of '$1' is null" >&2
	exit 1
fi


if ! ifconfig $1 $HostIp up &> "/dev/null"
then
	echo "_activate_target.sh: Cannot activate the device '$1'" >&2
	exit 1
fi


