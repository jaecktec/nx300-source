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

set_test_bin_path


############### check root ###############
if [ $UID -ne 0 ]
then
	echo "_save_all_result_to_db.sh: This script needs root permission" >&2
	exit 1
fi


############## check args ###############
if [ $# -ne 3 ]
then
	echo "_save_all_result_to_db.sh <test result home> <release version> <last commit id>" >&2
	exit 1
fi



############## check test dir #############
ResultHome=${1%/}
ReleaseVersion=$2
LastCommitId=$3
TestDir=$ResultHome/$ReleaseVersion-$LastCommitId
if [ -z "$TestDir" -o ! -e $TestDir -o ! -d $TestDir ]
then
	echo "_save_all_result_to_db.sh: $TestDir is not a directory" >&2
	exit 1
fi



############ get test info ###########
TestInfo=`select_test $ReleaseVersion $LastCommitId`
if [ -z "$TestInfo" ]
then
	echo "_save_all_result_to_db.sh: No item ($ReleaseVersion, $LastCommitId)" >&2
	exit 1
fi




####### initial test results #######
echo "_save_all_result_to_db.sh: Parse initial tests"
for Directory in `ls $TestDir | grep usb[0-9]*-initial`
do
	_update_result_to_db.sh $ResultHome $ReleaseVersion $LastCommitId $Directory
done


####### test results #######
echo "_save_all_result_to_db.sh: Parse tests"
for Directory in `ls -v $TestDir | grep 'usb[0-9]*-' | grep -v 'initial'`
do
	_update_result_to_db.sh $ResultHome $ReleaseVersion $LastCommitId $Directory
done

exit 0



