#!/bin/sh

#######################################################
#
# run_test.sh <TestName> <TestID> <Url>
#
#######################################################


source /mnt/nfs/tools/config


print_usage() {
	echo "run_test.sh: run_test.sh $*" >&2
	echo "run_test.sh: run_test.sh <TestName> <TestID> <Url>" >&2
}




############### check args ##################

if [ $# -ne 3 ]
then
	print_usage
	exit 1
fi

TestName=$1
if [ -z "$TestName" ]
then
	print_usage
	exit 1
fi

TestID=$2
if [ -z "$TestID" ]
then
	print_usage
	exit 1
fi

Url=$3
if [ -z "$Url" ]
then
	print_usage
	exit 1
fi

############## get test options #############
NeedCapture="$NEED_CAPTURE"
FakeEventList=""
ListCnt=0
FakeEventList="$FAKE_EVENT_LIST"
for Event in $FakeEventList
do
	ListCnt=`expr $ListCnt + 1`
done



############# create test directory ################

TestDir="$TARGET_MOUNT_DIR/$TestName/$TestID"

if [ -e $TestDir -a -d $TestDir ]
then
	echo "run_test.sh: $TestDir is already exists" >&2
	exit 1
fi

mkdir -p $TestDir
#chown 5000:5000 $TestDir
cd $TestDir

TestDlog="$TestDir/dlog.txt"
ResultLogFile="$TestDir/log.txt"
touch $ResultLogFile
sync

get_dlog() {
	dlogutil -t 3000 > $TestDlog
}


################# start test #####################

echo "TestName: $TestName" >> $ResultLogFile
echo "Url: $Url" >> $ResultLogFile
echo "NeedCapture: $NeedCapture" >> $ResultLogFile
echo "FakeEventList: $FakeEventList" >> $ResultLogFile



if ! $AUTO_TEST_TOOL_BIN test_started
then
	echo "Error: Failed to start test" >> $ResultLogFile
	exit 1
fi

sync

BrowserPID=`$AUTO_TEST_TOOL_BIN loadurl $Url`
if [ "0" != $? -o -z "$BrowserPID" ]
then
	pgrep -x browser | xargs kill -9

	BrowserPID=`$AUTO_TEST_TOOL_BIN loadurl $Url`
	if [ "0" != $? -o -z "$BrowserPID" ]
	then
		echo "Error: Failed to open url : $Url" >> $ResultLogFile
		get_dlog
		killall browser
		exit 1
	fi
fi

echo "LOG: Loading $Url with $BrowserPID" >> $ResultLogFile
WaitingCnt=0
ExitVal=0
NeedKill=0

while [ 1 ]
do
	sleep 1
	WaitingCnt="`expr $WaitingCnt + 1`"

	Loading=`$AUTO_TEST_TOOL_BIN get loading`
	if [ "$?" != "0" ]
	then
		echo "Error: Failed to get loading" >> $ResultLogFile
		ExitVal=1
		break
	fi

	LoadStart=`$AUTO_TEST_TOOL_BIN get load_start`
	if [ "$?" != "0" ]
	then
		echo "Error: Failed to get load_start" >> $ResultLogFile
		ExitVal=1
		break
	fi

	LoadEnd=`$AUTO_TEST_TOOL_BIN get load_end`
	if [ "$?" != "0" ]
	then
		echo "Error: Failed to get load_end" >> $ResultLogFile
		ExitVal=1
		break
	fi

	if [ "0" == "$Loading" -a "0" != "$LoadStart" ]
	then
		echo "Start: $LoadStart" >> $ResultLogFile
		echo "End: $LoadEnd" >> $ResultLogFile

		if [ $LoadStart -gt $LoadEnd ]
		then
			echo "Error: Load finish error" >> $ResultLogFile
			get_dlog
			ExitVal=1
		else
			echo "Result: OK" >> $ResultLogFile
		fi
		break
	elif [ -z "`ps -p $BrowserPID | grep -v PID`" ]
	then
		echo "LOG: Browser killed" >> $ResultLogFile
		sleep 1
		CrashCheckCnt=0
		while [ -n "`ps -ef | grep browser | grep -v grep`" -a $CrashCheckCnt -lt $WAITING_MAX_CNT ]
		do
			CrashCheckCnt=`expr $CrashCheckCnt + 1`
			sleep 1
		done
		sync

		BrowserCrash="`ls $CRASH_HOME_DIR/ | grep browser_$BrowserPID`"
		if [ -z "$BrowserCrash" ]
		then
			echo "Error: Silent kill" >> $ResultLogFile
			get_dlog
			sync
		else
			echo "Error: Killed by crash" >> $ResultLogFile
			get_dlog
			if [ -e $CRASH_HOME_DIR/$BrowserCrash ]
			then
				cp -rfa $CRASH_HOME_DIR/$BrowserCrash ./
				chmod 644 ./$BrowserCrash/files/*
				tar czf $BrowserCrash.tar.gz ./$BrowserCrash/
				sync
			fi
			echo "Crash: $BrowserCrash" >> $ResultLogFile
		fi
		ExitVal=1
		break
	fi

	if [ $WAITING_MAX_CNT -le $WaitingCnt ]
	then
		echo "Error: Time out" >> $ResultLogFile
		get_dlog
		sync
		NeedKill=1
		ExitVal=1
		break
	fi

	if [ 0 -lt $ListCnt ]
	then
		TmpLoopCnt=0
		SelectedEventId="`expr $RANDOM % $ListCnt`"
		for TmpEvent in $FakeEventList
		do
			if [ $TmpLoopCnt -eq $SelectedEventId ]
			then
				echo "LOG: emit event `$EMIT_FAKETOUCH_SH $TmpEvent`" >> $ResultLogFile
				break
			fi
			TmpLoopCnt=`expr $TmpLoopCnt + 1`
		done
	fi
done

if [ "yes" == "$NeedCapture" ]
then
	source /etc/profile.d/Xorg.sh
	screenshot bmp $TestDir/screen.bmp > "/dev/null"
fi

if [ "1" == "$NeedKill" ]
then
	kill -9 $BrowserPID
fi

cd $TARGET_MOUNT_DIR

sync

echo "LOG: done" >> $ResultLogFile

exit $ExitVal












