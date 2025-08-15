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





TestHome=${1%/}
if [ -z "$TestHome" ]
then
	echo "create_page.sh: Null TestHome" >&2
	exit 1
fi

IndexFile="$TestHome/index.html"

TestName=${TestHome##*/}
ReleaseVersion=${TestName%-*}
LastCommitId=${TestName##*-}
TestInfo=`select_test $ReleaseVersion $LastCommitId`
if [ -z "$TestInfo" ]
then
	echo "No item ($ReleaseVersion, $LastCommitId)" >&2
	exit 1
fi
LastCommitTime=`echo "$TestInfo" | cut -d '|' -f $AT_Q_FIELD_ID_LAST_COMMIT_TIME`
Status=`echo "$TestInfo" | cut -d '|' -f $AT_Q_FIELD_ID_STATUS`
BinPkgLink=`echo "$TestInfo" | cut -d '|' -f $AT_Q_FIELD_ID_BINPKG_LINK`
BinPkgName=${BinPkgLink##*/}
BinPkgLink=${BinPkgLink##/var/www} #TODO use buildbot url
BinPkgLink=`echo "$BinPkgLink" | sed -e "s/\//@@@SLASH@@@/g"`
DbgPkgLink=`echo "$TestInfo" | cut -d '|' -f $AT_Q_FIELD_ID_DBGPKG_LINK`
DbgPkgName=${DbgPkgLink##*/}
DbgPkgLink=${DbgPkgLink##/var/www} #TODO use buildbot url
DbgPkgLink=`echo "$DbgPkgLink" | sed -e "s/\//@@@SLASH@@@/g"`
GerritLink=`echo "$TestInfo" | cut -d '|' -f $AT_Q_FIELD_ID_GERRIT_LINK`
LastCommitMsg=`echo "$TestInfo" | cut -d '|' -f $AT_Q_FIELD_ID_LAST_COMMIT_MSG`
if [ `echo "$LastCommitMsg" | wc -c` -gt 80 ]; then
	LastCommitLog=`echo $LastCommitMsg | cut -b -75`...
fi
LastCommitMsgTmp=`echo "$LastCommitMsg" | sed -e "s/\//@@@SLASH@@@/g" | sed -e "s/\&/@@@AMP@@@/g"`

INDEX_HEADER_FILE=$AUTOTEST_HOME/bin/index.header




if ! sed -e "s/@@@TEST_TITLE@@@/$TestName/g" $INDEX_HEADER_FILE | \
     sed -e "s/@@@LAST_COMMIT_ID@@@/$LastCommitId/g" | \
     sed -e "s/@@@LAST_COMMIT_MSG@@@/$LastCommitMsgTmp/g" | \
     sed -e "s/@@@RELEASE_VERSION@@@/$ReleaseVersion/g" | \
     sed -e "s/@@@BINPKGLINK@@@/$BinPkgLink/g" | \
     sed -e "s/@@@DBGPKGLINK@@@/$DbgPkgLink/g" | \
     sed -e "s/@@@BINPKGNAME@@@/$BinPkgName/g" | \
     sed -e "s/@@@DBGPKGNAME@@@/$DbgPkgName/g" | \
     sed -e "s/@@@SLASH@@@/\//g" | \
     sed -e "s/@@@AMP@@@/\&/g" > $IndexFile
then
	echo "Failed to create index.html" >&2
	exit 1
fi

TABLE_TITLE="<tr class='title'><td class='td_url'>Url</td><td class='td_result'>Result</td><td class='td_capture'>Capture</td></tr>"
TmpResultOK=./.tmp_result_ok
echo "$TABLE_TITLE" > $TmpResultOK
TmpResultTimeout=./.tmp_result_timeout
echo "$TABLE_TITLE" > $TmpResultTimeout
TmpResultCrash=./.tmp_result_crash
echo "$TABLE_TITLE" > $TmpResultCrash
TmpResultError=./.tmp_result_error
echo "$TABLE_TITLE" > $TmpResultError
TmpResultSilent=./.tmp_result_silent
echo "$TABLE_TITLE" > $TmpResultSilent

CntOK=0
CntTimeout=0
CntCrash=0
CntError=0
CntSilent=0


for Directory in `ls $TestHome | grep -v usb*-initial`
do
	if [ ! -d $TestHome/$Directory ]
	then
		continue
	fi

	Name=""
	Url=""
	NeedCapture=""
	FakeEventList=""
	Start=""
	End=""
	Result=""
	Log=""
	Error=""
	Crash=""

	TmpResultFile=$TmpResultError
	rm -f ./.tmp_log
	while read line
	do
		TmpType=${line%%:*}
		TmpValue=${line#*:}
		TmpValue=${TmpValue# }

		case "$TmpType" in
			"Name"	) Name=$TmpValue;;
			"Url"	) Url=$TmpValue;;
			"NeedCapture"	) NeedCapture=$TmpValue;;
			"FakeEventList"	) FakeEventList=$TmpValue;;
			"Start"	) Start=$TmpValue;;
			"End"	) End=$TmpValue;;
			"Crash"	) Crash=$TmpValue;;
			"Log"	)
			echo "Log: $TmpValue" >> ./.tmp_log
			;;
			"Error" | "Result"	)
				if [ "OK" == "$TmpValue" ]
				then
					TmpResultFile="$TmpResultOK"
					CntOK=`expr $CntOK + 1`
					Result="$TmpValue"
				elif [ "Time out" == "$TmpValue" ]
				then
					CntTimeout=`expr $CntTimeout + 1`
					TmpResultFile="$TmpResultTimeout"
					Result="$TmpValue (180)"
				elif [ "Failed to start test" == "$TmpValue" ]
				then
					CntError=`expr $CntError + 1`
					TmpResultFile="$TmpResultError"
					Result="$TmpValue"
				elif [ "Failed to open url" == "${TmpValue%% : *}" ]
				then
					CntError=`expr $CntError + 1`
					TmpResultFile="$TmpResultError"
					Result="${TmpValue%% : *}"
				elif [ "Failed to get loading" == "$TmpValue" ]
				then
					CntError=`expr $CntError + 1`
					TmpResultFile="$TmpResultError"
					Result="$TmpValue"
				elif [ "Failed to get load_start" == "$TmpValue" ]
				then
					CntError=`expr $CntError + 1`
					TmpResultFile="$TmpResultError"
					Result="$TmpValue"
				elif [ "Failed to get load_end" == "$TmpValue" ]
				then
					CntError=`expr $CntError + 1`
					TmpResultFile="$TmpResultError"
					Result="$TmpValue"
				elif [ "Load finish error" == "$TmpValue" ]
				then
					CntError=`expr $CntError + 1`
					TmpResultFile="$TmpResultError"
					Result="$TmpValue"
				elif [ "Silent kill" == "$TmpValue" ]
				then
					CntSilent=`expr $CntSilent + 1`
					TmpResultFile="$TmpResultSilent"
					Result="$TmpValue"
				elif [ "Killed by crash" == "$TmpValue" ]
				then
					CntCrash=`expr $CntCrash + 1`
					TmpResultFile="$TmpResultCrash"
					Result="$TmpValue"
				fi
			;;
		esac
	done < $TestHome/$Directory/log.txt

	echo "<tr class='list'>" >> $TmpResultFile
	echo "<td><a href='$Url'>$Url</a></td>" >> $TmpResultFile
	echo "<td>" >> $TmpResultFile
	echo "<p>TestResult: <a href='$Directory/log.txt'>$Result</a>" >> $TmpResultFile
	echo "<ul>" >> $TmpResultFile

	if [ -n "$Crash" -a -e $TestHome/$Directory/$Crash ]
	then
		echo "<li><a href='$Directory/$Crash'>crash</a></li>" >> $TmpResultFile
	fi
	if [ -e $TestHome/$Directory/dlog.txt ]
	then
		echo "<li><a href='$Directory/dlog.txt'>dlog</a></li>" >> $TmpResultFile
	fi

	echo "</ul></p></td>" >> $TmpResultFile

	if [ -e $TestHome/$Directory/screen.bmp ]
	then
		convert $TestHome/$Directory/screen.bmp $TestHome/$Directory/screen.png
		rm -f $TestHome/$Directory/screen.bmp
	fi
	if [ -e $TestHome/$Directory/screen.png ]
	then
		echo "<td><a href='$Directory/screen.png'><img class='capture' src='$Directory/screen.png'/></a></td>" >> $TmpResultFile
	else
		echo "<td></td>" >> $TmpResultFile
	fi
	echo "</tr>" >> $TmpResultFile
done

SuccessFile="$TestHome/success.html"

InitialCrashList=""
InitialErrorList=""
for InitialTest in `ls $TestHome | grep usb[0-9]*-initial`
do
	InitialCrash="`grep 'Crash:' $TestHome/$InitialTest/log.txt`"
	InitialCrash=${InitialCrash#*: }
	if [ -n "$InitialCrash" ]
	then
		InitialCrashList="$InitialCrashList $InitialTest/$InitialCrash"
	fi

	InitialError="`grep 'Error:' $TestHome/$InitialTest/log.txt | head -n 1`"
	InitialError=${InitialError#*: }
	if [ -n "$InitialError" ]
	then
		InitialCrashList="$InitialCrashList $InitialTest/$InitialCrash"
	fi
done



if [ -z "$InitialCrashList" ]
then

	echo "<p><h2>Test Summary</h2>" >> $IndexFile
	echo "<ul><li>Crash: $CntCrash</li>" >> $IndexFile
	echo "<li>Timeout: $CntTimeout</li>" >> $IndexFile
	echo "<li>Silent Kill: $CntSilent</li>" >> $IndexFile
	echo "<li>Error: $CntError</li>" >> $IndexFile
	echo "<li>Success: $CntOK</li></ul></p>" >> $IndexFile

	cp $IndexFile $SuccessFile

	echo "<p><h2>Crash List</h2>" >> $IndexFile
	if [ 0 -lt $CntCrash ]
	then
		echo "<table>" >> $IndexFile
		cat $TmpResultCrash >> $IndexFile
		echo "</table>" >> $IndexFile
	else
		echo "<p>No crash</p>" >> $IndexFile
	fi
	echo "</p>" >> $IndexFile


	echo "<p><h2>Timeout List</h2>" >> $IndexFile
	if [ 0 -lt $CntTimeout ]
	then
		echo "<table>" >> $IndexFile
		cat $TmpResultTimeout >> $IndexFile
		echo "</table>" >> $IndexFile
	else
		echo "<p>No Timeout</p>" >> $IndexFile
	fi
	echo "</p>" >> $IndexFile

	echo "<p><h2>Silent Kill List</h2>" >> $IndexFile
	if [ 0 -lt $CntSilent ]
	then
		echo "<table>" >> $IndexFile
		cat $TmpResultSilent >> $IndexFile
		echo "</table>" >> $IndexFile
	else
		echo "<p>No Silent kill</p>" >> $IndexFile
	fi
	echo "</p>" >> $IndexFile

	echo "<p><h2>Error List</h2>" >> $IndexFile
	if [ 0 -lt $CntError ]
	then
		echo "<table>" >> $IndexFile
		cat $TmpResultError >> $IndexFile
		echo "</table>" >> $IndexFile
	else
		echo "<p>No Error</p>" >> $IndexFile
	fi
	echo "</p>" >> $IndexFile

	echo "<p><h2><a href='success.html'>Success List</a></h2></p>" >> $IndexFile

	echo "<p><h2>Success List</h2>" >> $SuccessFile
	if [ 0 -lt $CntOK ]
	then
		echo "<table>" >> $SuccessFile
		cat $TmpResultOK >> $SuccessFile
		echo "</table>" >> $SuccessFile
	else
		echo "<p>No Success</p>" >> $SuccessFile
	fi
	echo "</p>" >> $SuccessFile
else
	echo "<p><h2>Browser open failed with crash</h2>" >> $IndexFile
	echo "<ul>" >> $IndexFile
	for InitialCrash in $InitialCrashList
	do
		echo "<li><a href='$InitialCrash'>${InitialCrash##*/}</a></li>" >> $IndexFile
	done
	echo "</ul>" >> $IndexFile
fi

echo "</body></html>" >> $IndexFile
echo "</body></html>" >> $SuccessFile

################ summary file  #################

TestSummary="/var/www/$ReleaseVersion-$LastCommitTime.summary"

echo "<td><a href='$TestName/'>`date -d @$LastCommitTime`</a></td>" > $TestSummary
echo "<td>$ReleaseVersion</td>" >> $TestSummary
echo "<td><a href='$GerritLink'>$LastCommitId $LastCommitMsg</a></td>" >> $TestSummary
#echo "<td>$LastCommitMsg</td>" >> $TestSummary
echo "<td>$CntCrash</td>" >> $TestSummary
echo "<td>$CntTimeout</td>" >> $TestSummary
echo "<td>$CntSilent</td>" >> $TestSummary
echo "<td>$CntError</td>" >> $TestSummary
echo "<td>$CntOK</td>" >> $TestSummary



################# master page ####################

MAIN_INDEX_HTML="/var/www/index.html"
echo "<html><header><title>TIZEN Crash Test</title>" > $MAIN_INDEX_HTML
echo "<link rel=\"stylesheet\" type=\"text/css\" href=\"test.css\" /></header>" >> $MAIN_INDEX_HTML
echo "<body>" >> $MAIN_INDEX_HTML
echo "<h1>TIZEN Crash Test</h1>" >> $MAIN_INDEX_HTML

echo "<h2>Index</h2>" >> $MAIN_INDEX_HTML
echo "<p><dl>" >> $MAIN_INDEX_HTML
echo "<dt>TestDateTime</dt><dd>Test start time.</dd>" >> $MAIN_INDEX_HTML
echo "<dt>TargetVersion</dt><dd>Base release version.</dd>" >> $MAIN_INDEX_HTML
echo "<dt>LastCommit</dt><dd>Last commit message.</dd>" >> $MAIN_INDEX_HTML
echo "<dt>Crash</dt><dd>Number of failed tests by crash.<br>(Browser was crashed while page loading)</dd>" >> $MAIN_INDEX_HTML
echo "<dt>Timeout</dt><dd>Number of failed tests by timeout.<br>(Load finished event is not received till 30 seconds)</dd>" >> $MAIN_INDEX_HTML
echo "<dt>Silent</dt><dd>Number of failed tests by silent kill.<br>(Browser was unexpectedly exited without crash. e.g. OOM)</dd>" >> $MAIN_INDEX_HTML
echo "<dt>Error</dt><dd>Number of failed tests by test system error.</dd>" >> $MAIN_INDEX_HTML
echo "<dt>Success</dt><dd>Number of successed tests.</dd>" >> $MAIN_INDEX_HTML
echo "</dl></p>" >> $MAIN_INDEX_HTML

echo "<h2>Test list</h2>" >> $MAIN_INDEX_HTML
echo "<table><tr>" >> $MAIN_INDEX_HTML
echo "<td>TestDateTime</td>" >> $MAIN_INDEX_HTML
echo "<td>TargetVersion</td>" >> $MAIN_INDEX_HTML
echo "<td>LastCommit</td>" >> $MAIN_INDEX_HTML
echo "<td>Crash</td>" >> $MAIN_INDEX_HTML
echo "<td>Timeout</td>" >> $MAIN_INDEX_HTML
echo "<td>Silent</td>" >> $MAIN_INDEX_HTML
echo "<td>Error</td>" >> $MAIN_INDEX_HTML
echo "<td>Success</td>" >> $MAIN_INDEX_HTML
echo "</tr>" >> $MAIN_INDEX_HTML

cd /var/www
for SummaryFile in `ls -r *.summary`
do
	echo "<tr>" >> $MAIN_INDEX_HTML
	cat $SummaryFile >> $MAIN_INDEX_HTML
	echo "</tr>" >> $MAIN_INDEX_HTML
done

echo "</table></body></html>" >> $MAIN_INDEX_HTML

sync

exit 0
