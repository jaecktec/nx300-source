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

while true
do

	##### get test data #####
	TestState=""
	FailedTime=""
	SuccessTime=""
	while read TmpState TmpFailedTime TmpSuccessTime
	do
		TestState=$TmpState
		FailedTime=$TmpFailedTime
		SuccessTime=$TmpSuccessTime
		echo "prepare_next_test_item.sh: test_state:$TestState"
	done < $AUTOTEST_TEST_STATE
	if [ -z "$TestState" ]
	then
		echo "prepare_next_test_item.sh: Null test state" >&2
		exit 1
	fi

	########## get next test data ############
	SelectedTest=""

	if [ "$TestState" == "$TEST_STATE_REGRESSION" ]
	then
		echo "prepare_next_test_item.sh: regression state. from:$FailedTime to:$SuccessTime"
		SelectedTest="`get_last_status_test_between $AT_Q_STATUS_WAITING $FailedTime $SuccessTime`"
		if [ "$?" != "0" ]
		then
			echo "prepare_next_test_item.sh: Failed to get regression test info" >&2
			exit 1
		fi
	fi

	if [ -z "$SelectedTest" ]
	then
		echo "prepare_next_test_item.sh: prepare latest test"
		SelectedTest="`sqlite3 $DBPATH "$AT_SELECT_LATEST_WAITING_TEST;"`"
		if [ "$?" != "0" ]
		then
			echo "prepare_next_test_item.sh: Failed to get latest test info" >&2
			exit 1
		fi
	fi

	### prepare test ###
	if [ -n "$SelectedTest" ]
	then
		echo "prepare_next_test_item.sh: SelectedTest: $SelectedTest"
		NextReleaseVersion=`echo "$SelectedTest" | cut -d '|' -f $AT_Q_FIELD_ID_RELEASE_VERSION`
		NextLastCommitId=`echo "$SelectedTest" | cut -d '|' -f $AT_Q_FIELD_ID_LAST_COMMIT_ID`

		_prepare_test_item.sh "$NextReleaseVersion" "$NextLastCommitId"
	else
		echo "prepare_next_test_item.sh: No next test to prepare"
	fi

	sleep 5
done
