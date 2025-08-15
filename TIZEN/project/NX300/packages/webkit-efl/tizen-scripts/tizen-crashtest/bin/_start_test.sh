#!/bin/bash

source ~/.autotest.cfg

if ! source $AUTOTEST_HOME/bin/config
then
	exit 1
fi


if ! source $AUTOTEST_HOME/bin/db_queries
then
	exit 1
fi

############### check root ###############
if [ $UID -ne 0 ]
then
	echo "_start_test.sh: This script needs root permission" >&2
	exit 1
fi


######### check args ##############
if [ $# -ne 3 ]
then
	echo "_start_test.sh <ReleaseVersion> <LastCommitId> <AddrListFile>"
	exit 1
fi


######## check autotest db #######

if ! _check_autotest_db.sh
then
	echo "_start_test.sh: Failed to check database file" >&2
	exit 1
fi

TestInfo=`select_prepared_test $1 $2`
ReleaseVersion=`echo "$TestInfo" | cut -d '|' -f $AT_Q_FIELD_ID_RELEASE_VERSION`
LastCommitId=`echo "$TestInfo" | cut -d '|' -f $AT_Q_FIELD_ID_LAST_COMMIT_ID`
BinPkgLink=`echo "$TestInfo" | cut -d '|' -f $AT_Q_FIELD_ID_BINPKG_LINK`
DbgPkgLink=`echo "$TestInfo" | cut -d '|' -f $AT_Q_FIELD_ID_DBGPKG_LINK`

if [ -z "$ReleaseVersion" ]
then
	echo "_start_test.sh: Null release version" >&2
	exit 1
fi

if [ -z "$LastCommitId" ]
then
	echo "_start_test.sh: Null last commit id" >&2
	exit 1
fi

if [ -z "$BinPkgLink" ]
then
	echo "_start_test.sh: Null bin pkg link" >&2
	exit 1
fi

if [ -z "$DbgPkgLink" ]
then
	echo "_start_test.sh: Null dbg pkg link" >&2
	exit 1
fi


########## set test to 'doing' ###########
start_test $ReleaseVersion $LastCommitId

echo "Start Test"
echo "ReleaseVersion: $ReleaseVersion"
echo "LastCommitId: $LastCommitId"
echo "BinPkgLink: $BinPkgLink"
echo "DbgPkgLink: $DbgPkgLink"


#TODO Download pkgs from buildbot
BinPkgPath="$BinPkgLink"
DbgPkgPath="$DbgPkgLink"



################## prepare targets ##################

AvailableTargetList=""
AvailableTargetNum=0

for TargetName in "`_get_target_list.sh`"
do
	if ! _prepare_target.sh $TargetName $ReleaseVersion $BinPkgPath $DbgPkgPath
	then
		echo "_start_test.sh: Failed to prepare target $TargetName" >&2
		continue
	fi

	AvailableTargetList="$AvailableTargetList $TargetName"
	AvailableTargetNum=`expr $AvailableTargetNum + 1`
done


if [ $AvailableTargetNum -eq 0 -o -z "$AvailableTargetList" ]
then
	echo "_start_test.sh: No available targets" >&2
	finish_test $AT_Q_STATUS_PREPARED $ReleaseVersion $LastCommitId
	exit 1
fi


echo "Start test with $AvailableTargetList!"



TestName="$ReleaseVersion-$LastCommitId"

#TODO Multiple Target...
_do_test.sh $TargetName $TestName $3
#TargetIp="`_get_target_ip_of_target.sh $TargetName`"
#if [ -z "$TargetIp" ]
#then
#	echo "_start_test.sh: Target ip of '$TargetName' is null" >&2
#	finish_test $AT_Q_STATUS_PREPARED $ReleaseVersion $LastCommitId
#	sync
#	exit 1
#fi
#
#
##################### finish test ####################
#if ! _connect_to_target.sh $TargetIp chown $AUTOTEST_USER_ID:$AUTOTEST_USER_ID $TARGET_MOUNT_DIR/$TestName -R
#then
#	echo "_start_test.sh: Failed to change owner" >&2
#	finish_test $AT_Q_STATUS_PREPARED $ReleaseVersion $LastCommitId
#	sync
#	exit 1
#fi
echo "End Test"
rm -rf /var/www/$TestName
if ! mv $HOST_MOUNT_DIR/$TestName /var/www
then
	echo "_start_test.sh: Failed to move test result folder" >&2
	finish_test $AT_Q_STATUS_PREPARED $ReleaseVersion $LastCommitId
	sync
	exit 1
fi
sync
if ! _create_page.sh /var/www/$TestName
then
	echo "start_next_test.sh: Failed create result page" >&2
	finish_test $AT_Q_STATUS_PREPARED $ReleaseVersion $LastCommitId
	exit 1
fi

finish_test $AT_Q_STATUS_FINISHED $ReleaseVersion $LastCommitId

exit 0



