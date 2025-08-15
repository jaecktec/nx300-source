#!/bin/bash

print_usage() {
	echo "connect_target.sh <option>" >&2
	echo "   -n <name> : device name (e.g. usb0)" >&2
	echo "   -m : mount" >&2
	echo "   -c : change mode" >&2
	echo "" >&2
	exit 1
}

source ~/.autotest.cfg

if ! source $AUTOTEST_HOME/bin/config
then
	exit 1
fi


set_test_bin_path

############### check root ###############
if [ $UID -ne 0 ]
then
	echo "connect_target.sh: This script needs root permission" >&2
	exit 1
fi


######### check args ##########
while getopts ":n:mc" Option
do
	case $Option in
		n	) TargetName=$OPTARG;;
		m	) NeedMount=1;;
		c	) NeedChangeMode=1;;
		*	) print_usage;;
	esac
done
shift $(($OPTIND - 1))

if [ -z "$TargetName" ]
then
	print_usage
	exit 1
fi

########### activate target ############

if ! _activate_target.sh $TargetName
then
	echo "connect_target.sh: Failed to activate '$TargetName'" >&2
	exit 1
fi

HostIp="`_get_host_ip_of_target.sh $TargetName`"
if [ -z "$HostIp" ]
then
	echo "connect_target.sh: Host ip of '$TargetName' is null" >&2
	exit 1
fi

TargetIp="`_get_target_ip_of_target.sh $TargetName`"
if [ -z "$TargetIp" ]
then
	echo "connect_target.sh: Target ip of '$TargetName' is null" >&2
	exit 1
fi



########## mount ##############
if [ $NeedMount ]
then
	if ! _connect_to_target.sh $TargetIp mount -t nfs $HostIp:$HOST_MOUNT_DIR $TARGET_MOUNT_DIR -o nolock,tcp
	then
		exit 1
	fi
fi


########## target mode change ###########
if [ $NeedChangeMode ]
then
	if ! _connect_to_target.sh $TargetIp change-booting-mode.sh --update
	then
		exit 1
	fi
fi


######### connect to target #########
_connect_to_target.sh $TargetIp




