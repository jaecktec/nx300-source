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

print_usage() {
	echo "_do_test.sh <TargetName> <TestName> <AddrListFile>" >&2
}



############### check root ###############
if [ $UID -ne 0 ]
then
	echo "_do_test.sh: This script needs root permission" >&2
	exit 1
fi

######### check args ############
if [ $# -ne 3 ]
then
	print_usage
	exit 1
fi
TargetName="$1"
TargetIp="`_get_target_ip_of_target.sh $TargetName`"
if [ -z "$TargetIp" ]
then
	echo "_do_test.sh: Target ip of '$TargetName' is null" >&2
	exit 1
fi
TestName="$2"
AddrListFile="$3"
EventList="$FAKE_EVENT_LIST"
ReleaseVersion=${TestName%-*}
LastCommitId=${TestName##*-}



############## default test #################
echo "_do_test.sh: [$TestName initial] Start"
TestID="$TargetName-initial"
if ! _connect_to_target.sh $TargetIp $RUNTEST_SCRIPT $TestName $TestID $BLANK_PAGE
then
	echo "_do_test.sh: Initial test failed." >&2
fi
echo "_do_test.sh: [$TestName initial] End"
_update_result_to_db.sh $HOST_MOUNT_DIR $ReleaseVersion $LastCommitId $TestID
TestResult="$?"
if [ $TestResult -eq $TEST_RESULT_ID_CRASH -o $TestResult -eq $TEST_RESULT_ID_SILENT ]
then
	exit 1
fi
sleep 1



############## do load test #################

TmpIndex=0
while read line
do
	AddrList[$TmpIndex]=$line
	TmpIndex=`expr $TmpIndex + 1`
done < $AddrListFile


MaxLen=$TmpIndex
TmpIndex=0
CrashExists=false
while [ $TmpIndex -lt $MaxLen ]
do
	Url=${AddrList[$TmpIndex]}
	TestID="$TargetName-$TmpIndex"
	echo "_do_test.sh: [$TestName $TmpIndex $Url] Start"
	TestTimeOut=1
	if ! _connect_to_target.sh $TargetIp $RUNTEST_SCRIPT $TestName $TestID "$Url"
	then
		echo "_do_test.sh: Test $Url failed." >&2
		TestTimeOut=3
	fi
	echo "_do_test.sh: [$TestName $TmpIndex $Url] End"
	_update_result_to_db.sh $HOST_MOUNT_DIR $ReleaseVersion $LastCommitId $TestID
	TestResult="$?"
	if [ $TestResult -eq $TEST_RESULT_ID_CRASH ]
	then
		CrashExists=true
	fi
	TmpIndex=`expr $TmpIndex + 1`
	sleep $TestTimeOut
done

if $CrashExists
then
	echo "_do_test.sh: Crash exists..."
	if [ "$TEST_STATE_DEFAULT" == "`cat $AUTOTEST_TEST_STATE | cut -d ' ' -f 1`" ]
	then
		echo "_do_test.sh: Set test state to regression"
		CrashTime=`get_commit_index $LastCommitId`
		if [ -z "$CrashTime" ]
		then
			echo "_do_test.sh: Null crash time" >&2
			exit 1
		fi
		SuccessTime=`select_last_success_test_before $CrashTime | cut -d '|' -f $AT_Q_FIELD_ID_LAST_COMMIT_TIME`
		if [ -z "$SuccessTime" ]
		then
			echo "_do_test.sh: Null success time" >&2
			exit 1
		fi
		set_regression_test_state $CrashTime $SuccessTime
	fi
fi


