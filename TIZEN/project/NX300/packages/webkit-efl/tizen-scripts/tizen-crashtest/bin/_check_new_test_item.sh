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




###### pull webkit git ######
echo "_check_new_test_item.sh: Sync source (Latest git)"
WebKitHomeDir=$WEBKIT_CHECK_DIR

if ! cd $WebKitHomeDir
then
	echo "_check_new_test_item.sh: Failed to move to $WebKitHomeDir" >&2
	exit 1
fi

echo "_check_new_test_item.sh: git pull"

if ! git pull &> "/dev/null"
then
	echo "_check_new_test_item.sh: git pull failed" >&2
	exit 1
fi



##### get last commit id ######
LastCommit="`git log -n 1 --oneline`"
LastCommitTime=`git log -n 1 --date=raw | grep "Date:" | head -n 1 | sed -e "s/Date:   //"`
LastCommitTime=${LastCommitTime%% *}
LastCommitId="${LastCommit%% *}"
LastCommitMsg="${LastCommit#* }"
LastCommitMsg=`echo $LastCommitMsg | sed -e 's/"/\&quot;/g' | sed -e "s/'/\&\#39;/g" | sed -e 's/|/\&\#124;/g'`
GerritLink="$GITWEB_URL$LastCommitId"
echo "_check_new_test_item.sh: LastCommitId: $LastCommitId"
echo "_check_new_test_item.sh: LastCommitTime: $LastCommitTime"
echo "_check_new_test_item.sh: LastCommitMsg: $LastCommitMsg"
echo "_check_new_test_item.sh: GerritLink: $GerritLink"




###### get webkit base version ######
WebKitBaseVersion="`grep "webkit-engine (" $WebKitHomeDir/debian/changelog | head -n 1 | cut -d '(' -f 2 | cut -d ')' -f 1`"
echo "_check_new_test_item.sh: WebKitBaseVersion: $WebKitBaseVersion"
if [ -z "$WebKitBaseVersion" ]
then
	echo "_check_new_test_item.sh: Null webkit base version" >&2
	exit 1
fi



###### get release version ######
#ReleaseVersion=`_get_release_version.sh "$WebKitBaseVersion"`
ReleaseVersion=`$RELEASE_CONNECT $GET_LATEST_RELEASE_NAME`
echo "_check_new_test_item.sh: ReleaseVersion: $ReleaseVersion"
if [ -z "$ReleaseVersion" ]
then
	echo "_check_new_test_item.sh: Null release version" >&2
	exit 1
fi



###### check if already exists #######
_check_autotest_db.sh

if test_exists $ReleaseVersion $LastCommitId
then
	echo "_check_new_test_item.sh: Already exists ($ReleaseVersion, $LastCommitId, $LastCommitMsg)" >&2
	exit 1
fi


############ add new test ################
add_new_test_list "$LastCommitTime" "$ReleaseVersion" "$LastCommitId" "$GerritLink" "$LastCommitMsg"



cd -

exit 0


