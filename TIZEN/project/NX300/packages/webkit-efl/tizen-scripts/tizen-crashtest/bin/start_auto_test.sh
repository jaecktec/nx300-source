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

########## set path #########
set_test_bin_path

############## check root ###############
if [ $UID -ne 0 ]
then
	echo "_start_auto_test.sh: This script needs root permission" >&2
	exit 1
fi


########## check args ###############
if [ $# -ne 0 -a $# -ne 3 ]
then
	echo "start_auto_test.sh [<release version> <last commit id> <url list file>]" >&2
	exit 1
fi

if [ $# -eq 3 ]
then
	############## check doing ############
	if ! is_idle
	then
		echo "start_auto_test.sh: Some test is doing now. Clear doing tests" >&2
		if ! clear_all_doing
		then
			echo "start_auto_test.sh: Failed to clear doing tests" >&2
			exit 1
		fi
	fi

	_start_test.sh $1 $2 $3
fi


################  do test  ####################
while true
do
	############## check doing ############
	if ! is_idle
	then
		echo "start_auto_test.sh: Some test is doing now. Clear doing tests" >&2
		if ! clear_all_doing
		then
			echo "start_auto_test.sh: Failed to clear doing tests" >&2
			exit 1
		fi
	fi


	##### get test data #####
	TestState=""
	FailedTime=""
	SuccessTime=""
	while read TmpState TmpFailedTime TmpSuccessTime
	do
		TestState=$TmpState
		FailedTime=$TmpFailedTime
		SuccessTime=$TmpSuccessTime
		echo "start_auto_test.sh: test_state:$TestState"
	done < $AUTOTEST_TEST_STATE
	if [ -z "$TestState" ]
	then
		echo "start_auto_test.sh: Null test state" >&2
		exit 1
	fi

	########## get next test data ############
	SelectedTest=""
	AddrListFile=""
	case "$TestState" in
		$TEST_STATE_DEFAULT )
			echo "start_auto_test.sh: default state"
			SelectedTest="`sqlite3 $DBPATH "$AT_SELECT_LATEST_PREPARED_TEST;"`"
			if [ "$?" != "0" ]
			then
				echo "start_auto_test.sh: Failed to get latest test info" >&2
				exit 1
			fi
			AddrListFile="$ADDR_LIST_FILE"
			;;
		$TEST_STATE_REGRESSION )
			echo "start_auto_test.sh: regression state. from:$FailedTime to:$SuccessTime"
			SelectedTest="`get_last_status_test_between $AT_Q_STATUS_PREPARED $FailedTime $SuccessTime`"
			if [ "$?" != "0" ]
			then
				echo "start_auto_test.sh: Failed to get regression test info" >&2
				exit 1
			fi
			sqlite3 $DBPATH "$AT_R_SELECT_CRASHED_URL" > $REG_ADDR_LIST_FILE
			if [ "$?" != "0" ]
			then
				echo "start_auto_test.sh: Failed to get crashed url list" >&2
				exit 1
			fi
			sync
			AddrListFile="$REG_ADDR_LIST_FILE"
			;;
		* )
			echo "start_auto_test.sh: Invalid test state" >&2
			;;
	esac

	### start test ###
	if [ -n "$SelectedTest" ]
	then
		echo "start_auto_test.sh: SelectedTest: $SelectedTest"
		NextReleaseVersion=`echo "$SelectedTest" | cut -d '|' -f $AT_Q_FIELD_ID_RELEASE_VERSION`
		NextLastCommitId=`echo "$SelectedTest" | cut -d '|' -f $AT_Q_FIELD_ID_LAST_COMMIT_ID`
		_start_test.sh $NextReleaseVersion $NextLastCommitId $AddrListFile
	else
		echo "start_auto_test.sh: No next test to start"
		if [ "$TestState" == "$TEST_STATE_REGRESSION" ]
		then
			if [ -z "`get_last_status_test_between $AT_Q_STATUS_WAITING $FailedTime $SuccessTime`" ]
			then
				echo "start_auto_test.sh: No regression test. Set default state"
				set_default_test_state
			fi
		fi
	fi

	sleep 10
done



