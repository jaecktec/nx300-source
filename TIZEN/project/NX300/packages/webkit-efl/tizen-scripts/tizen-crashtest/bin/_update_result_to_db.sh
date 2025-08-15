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
	echo "_update_result_to_db.sh: This script needs root permission" >&2
	exit 1
fi


############## check args ###############
if [ $# -ne 4 ]
then
	echo "_update_result_to_db.sh $*" >&2
	echo "_update_result_to_db.sh <test result home> <release version> <last commit id> <test id>" >&2
	exit 1
fi


############## check test dir #############
ResultHome=${1%/}
ReleaseVersion=$2
LastCommitId=$3
TestId=$4
TestDir=$ResultHome/$ReleaseVersion-$LastCommitId
if [ -z "$TestDir" -o ! -e $TestDir -o ! -d $TestDir ]
then
	echo "_update_result_to_db.sh: $TestDir is not a directory" >&2
	exit 1
fi



############# parse each tests ###############
parse_test() {
	if [ ! -e $TestDir/$TestId ]
	then
		echo "parse_test(): There is no test folder $TestId" >&2
		exit $TEST_RESULT_ID_NULL
	fi
	TestLogFile="$TestDir/$TestId/log.txt"
	if [ ! -e $TestLogFile ]
	then
		echo "parse_test(): There is no test log in $TestId" >&2
		exit $TEST_RESULT_ID_NULL
	fi

	Url=""
	Result="$TEST_RESULT_NULL"
	ResultId=$TEST_RESULT_ID_NULL

	while read line
	do
		TmpType=${line%%:*}
		TmpValue=${line#*:}
		TmpValue=${TmpValue# }

		case "$TmpType" in
			"Url"	) Url=$TmpValue;;
			"Error" | "Result"	)
				if [ "OK" == "$TmpValue" ]
				then
					Result="$TEST_RESULT_SUCCESS"
					ResultId=$TEST_RESULT_ID_SUCCESS
				elif [ "Time out" == "$TmpValue" ]
				then
					Result="$TEST_RESULT_TIMEOUT"
					ResultId=$TEST_RESULT_ID_TIMEOUT
				elif [ "Failed to start test" == "$TmpValue" ]
				then
					Result="$TEST_RESULT_ERROR"
					ResultId=$TEST_RESULT_ID_ERROR
				elif [ "Failed to open url" == "${TmpValue%% : *}" ]
				then
					Result="$TEST_RESULT_ERROR"
					ResultId=$TEST_RESULT_ID_ERROR
				elif [ "Failed to get loading" == "$TmpValue" ]
				then
					Result="$TEST_RESULT_ERROR"
					ResultId=$TEST_RESULT_ID_ERROR
				elif [ "Failed to get load_start" == "$TmpValue" ]
				then
					Result="$TEST_RESULT_ERROR"
					ResultId=$TEST_RESULT_ID_ERROR
				elif [ "Failed to get load_end" == "$TmpValue" ]
				then
					Result="$TEST_RESULT_ERROR"
					ResultId=$TEST_RESULT_ID_ERROR
				elif [ "Load finish error" == "$TmpValue" ]
				then
					Result="$TEST_RESULT_ERROR"
					ResultId=$TEST_RESULT_ID_ERROR
				elif [ "Silent kill" == "$TmpValue" ]
				then
					Result="$TEST_RESULT_SILENT"
					ResultId=$TEST_RESULT_ID_SILENT
				elif [ "Killed by crash" == "$TmpValue" ]
				then
					Result="$TEST_RESULT_CRASH"
					ResultId=$TEST_RESULT_ID_CRASH
				fi
			;;
		esac
	done < $TestLogFile &> "/dev/null"

	echo "$TestId $Url $Result"
	return $ResultId
}



_save_test_info() {
	if [ $# -ne 4 ]
	then
		echo "_save_test_info() <TestFolder> <Url> <Result> <ResultId>" >&2
		return 1
	fi
	TestFolder=$1
	TestUrl=$2
	TestResult=$3
	TestResultId=$4
	if [ $TestResultId -eq $TEST_RESULT_ID_NULL ]
	then
		echo "_save_test_info(): Invalid Test Directory [$TestDir/$TestFolder]" >&2
	else
		TestResultLog="$TestDir/$TestFolder/log.txt"
		TestStart=""
		TestEnd=""
		TestCrash=""
		if [ ! -e $TestResultLog ]
		then
			echo "_save_test_info(): There is no result log file [$TestResultLog]" >&2
		else
			TestStart="`grep 'Start:' $TestResultLog | head -n 1`"
			TestStart=${TestStart#*:}
			TestStart=${TestStart# }

			TestEnd="`grep 'End:' $TestResultLog | head -n 1`"
			TestEnd=${TestEnd#*:}
			TestEnd=${TestEnd# }

			TestCrash="`grep 'Crash:' $TestResultLog | head -n 1`"
			TestCrash=${TestCrash#*:}
			TestCrash=${TestCrash# }
		fi
	fi

	if ! update_test_result_item "$ReleaseVersion" "$LastCommitId" "$TestFolder" "$TestUrl" "$TestStart" "$TestEnd" "$TestResult" "$TestCrash"
	then
		echo "_save_test_info(): Failed to save test result ($TestFolder $TestUrl $TestResult $TestResultId)" >&2
		return 1
	fi

	return 0
}


TestInfo=`parse_test`
TestResultId=$?
_save_test_info $TestInfo $TestResultId

exit $TestResultId






