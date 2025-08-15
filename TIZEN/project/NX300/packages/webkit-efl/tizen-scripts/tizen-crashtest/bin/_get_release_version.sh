#!/bin/bash

source ~/.autotest.cfg

if ! source $AUTOTEST_HOME/bin/config
then
	exit 1
fi


print_usage() {
	echo "get_release_version.sh <webkit base version>" >&2
}

if [ $# -ne 1 ]
then
	print_usage
	exit 1
fi

WebKitBaseVersion="$1"
WebKitReleaseName=`$RELEASE_CONNECT $GET_LATEST_RELEASE_NAME`
for ReleaseFolder in `$RELEASE_CONNECT "ls -r $RELEASE_PATH | grep ^$RELEASE_HEADER"`
do
	WebKitReleaseInfo="`$RELEASE_CONNECT "cat $RELEASE_PATH/$ReleaseFolder/information/*.pkgs.list | grep libwebkit-engine | sed -e 's/ii *libwebkit-engine *//' | cut -d ' ' -f 1"`"
	WebKitReleaseInfo="${WebKitReleaseInfo%.d2*}"
	if [ "$WebKitBaseVersion" == "$WebKitReleaseInfo" ]
	then
		WebKitReleaseName="$ReleaseFolder"
		break;
	fi
done

echo "$WebKitReleaseName"
exit 0





