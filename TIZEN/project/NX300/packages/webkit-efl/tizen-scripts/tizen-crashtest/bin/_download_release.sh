#!/bin/bash

source ~/.autotest.cfg

if ! source $AUTOTEST_HOME/bin/config
then
	exit 1
fi


print_usage() {
	echo "_download_release.sh <ReleaseVersion>" >&2
	echo "" >&2
}


################ check paramater #################
if [ $# -ne 1 ]
then
	print_usage
	exit 1
fi
ReleaseVersion="$1"



############# download release binary ################
if [ ! -e $AUTOTEST_BINARY_DIR/$ReleaseVersion ]
then
	echo "_download_release.sh download binary $ReleaseVersion"
	scp -pr $SSH_OPTION $RELEASE_ACCOUNT@$RELEASE_SERVER_IP:$RELEASE_PATH/$ReleaseVersion/$RELEASE_SUB_PATH $AUTOTEST_BINARY_DIR/$ReleaseVersion
	if [ "$?" != "0" ]
	then
		echo "_download_release.sh: Failed to download $ReleaseVersion" >&2
		exit 1
	fi
	sync
fi

#### check binary files
if [ -z "`ls $AUTOTEST_BINARY_DIR/$ReleaseVersion/ | grep \.pit`" ]
then
	echo "_download_release.sh: There is no pit file" >&2
	exit 1
fi
if [ -z "`ls $AUTOTEST_BINARY_DIR/$ReleaseVersion/ | grep \.tar | grep System`" ]
then
	echo "_download_release.sh: There is no System binary" >&2
	exit 1
fi
if [ ! -e $AUTOTEST_BINARY_DIR/$ReleaseVersion/$ReleaseVersion.tar.gz ]
then
	echo "_download_release.sh: There is no Platform binary" >&2
	exit 1
fi

exit 0

