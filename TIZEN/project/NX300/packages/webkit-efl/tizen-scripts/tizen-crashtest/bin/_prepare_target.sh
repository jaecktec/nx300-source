#!/bin/bash

source ~/.autotest.cfg

if ! source $AUTOTEST_HOME/bin/config
then
	exit 1
fi

print_usage() {
	echo "_prepare_target.sh <TargetName> <ReleaseVersion> <binpkg> <dbgpkg>" >&2
	echo "" >&2
}


############### check root ###############
if [ $UID -ne 0 ]
then
	echo "_prepare_target.sh: This script needs root permission" >&2
	exit 1
fi


################ check paramater #################
if [ $# -ne 4 ]
then
	print_usage
	exit 1
fi
TargetName="$1"
ReleaseVersion="$2"
TargetSLVersion="$SL_VERSION_HEADER/$ReleaseVersion"
BinPkg="$3"
if [ ! -e $BinPkg ]
then
	echo "_prepare_target.sh: There is no binary package ($BinPkg)" >&2
	exit 1
fi
if [ `expr match "${BinPkg##*/}" 'libwebkit-engine_[[:graph:]]*_armel.deb'` -lt 28 ]
then
	echo "_prepare_target.sh: This is not webkit binary package ($BinPkg)" >&2
	exit 1
fi
DbgPkg="$4"
if [ ! -e $DbgPkg ]
then
	echo "_prepare_target.sh: There is no debug package ($DbgPkg)" >&2
	exit 1
fi

if [ `expr match "${DbgPkg##*/}" 'libwebkit-engine-dbg_[[:graph:]]*_armel.deb'` -lt 32 ]
then
	echo "_prepare_target.sh: This is not webkit debug package ($DbgPkg)" >&2
	exit 1
fi



########### activate target ############
activate_target() {
	while true
	do
		if _activate_target.sh $TargetName
		then
			break;
		fi
		echo "activate_target(): Failed to activate '$TargetName'" >&2
		sleep 1
	done

}
activate_target



########## get target ip ########
TargetIp="`_get_target_ip_of_target.sh $TargetName`"
if [ -z "$TargetIp" ]
then
	echo "_prepare_target.sh: Target ip of '$TargetName' is null" >&2
	exit 1
fi

if ! ping $TargetIp -c 1 -W 3 > "/dev/null"
then
	echo "_prepare_target.sh: Cannot connect to target $TargetName($TargetIp)" >&2
	exit 1
fi


########## get current target source list version #############
CurrTargetSLVersion="`_connect_to_target.sh $TargetIp "cat $SOURCE_LIST_FILE | cut -d ' ' -f 3"`"
if [ -z "$CurrTargetSLVersion" ]
then
	echo "_prepare_target.sh: Null current target source list version" >&2
	exit 1
fi

echo "_prepare_target.sh: [$TargetSLVersion] [$CurrTargetSLVersion]"

############# prepare release binary ################
if [ "$TargetSLVersion" != "$CurrTargetSLVersion" ]
then
	if ! _download_release.sh $ReleaseVersion
	then
		echo "_prepare_target.sh: Failed to download release" >&2
		exit 1
	fi

	#### target flash
	$FLASH_BINARY $AUTOTEST_BINARY_DIR/$ReleaseVersion/*

	#### prepare target again
	rm -f $TMP_KNOWN_HOSTS
	activate_target

	########## get target ip ########
	TargetIp="`_get_target_ip_of_target.sh $TargetName`"
	if [ -z "$TargetIp" ]
	then
		echo "_prepare_target.sh: Target ip of '$TargetName' is null" >&2
		exit 1
	fi
	if ! ping $TargetIp -c 1 -W 3 > "/dev/null"
	then
		echo "_prepare_target.sh: Cannot connect to target $TargetName($TargetIp)" >&2
		exit 1
	fi
fi


############## prepare target tools ##############
if [ ! -e $HOST_MOUNT_DIR ]
then
	echo "_prepare_target.sh: There is no host mount dir [$HOST_MOUNT_DIR]" >&2
	exit 1
fi

if [ ! -e "$AUTOTEST_TARGET_TOOLS/$AUTO_TEST_TOOL_NAME" ]
then
	echo "_prepare_target.sh: No target binary tools" >&2
	exit 1
fi

if ! cp -rfa $AUTOTEST_TARGET_TOOLS $HOST_MOUNT_DIR
then
	echo "_prepare_target.sh: Failed to copy target tools" >&2
	exit 1
fi
sync


################ set target to autotest mode ###############
HostIp="`_get_host_ip_of_target.sh $TargetName`"
if [ -z "$HostIp" ]
then
	echo "_prepare_target.sh: Host ip of '$TargetName' is null" >&2
	exit 1
fi
_connect_to_target.sh $TargetIp mount -t nfs $HostIp:$HOST_MOUNT_DIR $TARGET_MOUNT_DIR -o nolock,tcp &> "/dev/null"
_connect_to_target.sh $TargetIp umount $TARGET_MOUNT_DIR &> "/dev/null"


if ! _connect_to_target.sh $TargetIp mount -t nfs $HostIp:$HOST_MOUNT_DIR $TARGET_MOUNT_DIR -o nolock,tcp
then
	echo "_prepare_target.sh: Failed to mount to host" >&2
	exit 1
fi

_connect_to_target.sh $TargetIp $ENABLE_AUTOTEST_SCRIPT &> "/dev/null"


########## check target network ##########
check_target_network() {
	while true
	do
		NetworkStatus="`_connect_to_target.sh $TargetIp "$AUTO_TEST_TOOL_BIN is_network_connected"`"
		if [ "$?" != "0" ]
		then
			echo "check_target_network(): Failed to check network status" >&2
			return 1
		elif [ "$NetworkStatus" == "on" ]
		then
			break;
		fi
		echo "Target network is off..." >&2
		sleep 1
	done
	return 0
}


if ! check_target_network
then
	exit 1
fi

echo "_prepare_target.sh: Target is prepared $ReleaseVersion"



################  install package #################
rm -f $HOST_MOUNT_DIR/*.deb
echo "_prepare_target.sh: Copy pkgs"
BinPkgFile=${BinPkg##*/}
DbgPkgFile=${DbgPkg##*/}
cp -f $BinPkg $HOST_MOUNT_DIR/$BinPkgFile
cp -f $DbgPkg $HOST_MOUNT_DIR/$DbgPkgFile

echo "_prepare_target.sh: install pkgs"

if ! _connect_to_target.sh $TargetIp dpkg -i $TARGET_MOUNT_DIR/$BinPkgFile
then
	echo "_prepare_target.sh: Failed to install webkit binary package" >&2
	exit 1
fi

### block installing dbg pkg : dbg pkg is too large to install
#if ! _connect_to_target.sh $TargetIp dpkg -i $TARGET_MOUNT_DIR/$DbgPkgFile
#then
#	echo "_prepare_target.sh: Failed to install webkit debug package" >&2
#	exit 1
#fi

exit 0

