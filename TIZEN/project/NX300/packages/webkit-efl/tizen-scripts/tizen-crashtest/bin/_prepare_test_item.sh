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
	echo "_prepare_test_item.sh <ReleaseVersion> <LastCommitId>" >&2
	echo "" >&2
}


################ check paramater #################
if [ $# -ne 2 ]
then
	print_usage
	exit 1
fi

ReleaseVersion="$1"
LastCommitId="$2"
echo "_prepare_test_item.sh: ReleaseVersion: $ReleaseVersion"
echo "_prepare_test_item.sh: LastCommitId: $LastCommitId"



if ! _download_release.sh $ReleaseVersion
then
	echo "_prepare_test_item.sh: Failed to download $ReleaseVersion" >&2
	exit 1
fi


###### checkout webkit repository ######
WebKitHomeDir=$WEBKIT_BUILD_DIR

if ! cd $WebKitHomeDir
then
	echo "_prepare_test_item.sh: Failed to move to $WebKitHomeDir" >&2
	exit 1
fi
if [ "master" != "`git branch | grep ^* | sed -e 's/* //'`" ]
then
	if ! git clean -df
	then
		echo "_prepare_test_item.sh: failed (git clean -df)." >&2
		exit 1
	fi
	if ! git checkout master
	then
		echo "_prepare_test_item.sh: failed (git checkout master)" >&2
		exit 1
	fi
fi

if ! git clean -df
then
	echo "_prepare_test_item.sh: failed (git clean -df)" >&2
	exit 1
fi

if ! git reset origin
then
	echo "_prepare_test_item.sh: failed (git reset origin)" >&2
	exit 1
fi

if ! git reset --hard
then
	echo "_prepare_test_item.sh: failed (git reset --hard)" >&2
	exit 1
fi

if ! git pull
then
	echo "_prepare_test_item.sh: failed (git pull)" >&2
	exit 1
fi

if ! git checkout $LastCommitId
then
	echo "_prepare_test_item.sh: failed (git checkout $LastCommitId)" >&2
	exit 1
fi


########## sync sbs source list version ########
WebKitBaseVersion="`grep "webkit-engine (" debian/changelog | head -n 1 | cut -d '(' -f 2 | cut -d ')' -f 1`"
TargetBinPkgName="libwebkit-engine_${WebKitBaseVersion#*:}_armel.deb"
TargetDbgPkgName="libwebkit-engine-dbg_${WebKitBaseVersion#*:}_armel.deb"
SLReleaseVersion="$SL_VERSION_HEADER/$ReleaseVersion"
echo "_prepare_test_item.sh: SLReleaseVersion: $SLReleaseVersion"
SLOrgVersion="`cat $SBS_ARM_ROOT$SOURCE_LIST_FILE | cut -d ' ' -f 3`"
echo "_prepare_test_item.sh: SLOrgVersion: $SLOrgVersion"
rm -f ../*.deb
if [ "$SLOrgVersion" != "$SLReleaseVersion" ]
then
	########### reset sbs
	sbs --reset
	SLOrgVersionHeader="`cat $SBS_ARM_ROOT$SOURCE_LIST_FILE | cut -d ' ' -f -2`"
	SLOrgVersionFooter="`cat $SBS_ARM_ROOT$SOURCE_LIST_FILE | cut -d ' ' -f 4-`"
	echo "$SLOrgVersionHeader $SLReleaseVersion $SLOrgVersionFooter" > $SBS_ARM_ROOT$SOURCE_LIST_FILE
	echo "_prepare_test_item.sh: SBSSourceList:`cat $SBS_ARM_ROOT$SOURCE_LIST_FILE`"
	sbs -et apt-get update
fi


######### build webkit package ###########
git clean -df
if ! sbs -b
then
	echo "_prepare_test_item.sh: failed (sbs -b)" >&2
	exit 1
fi



###### package getting #########
TargetPkgDir="$TEST_PKG_DIR/$ReleaseVersion-$LastCommitId"
mkdir -p $TargetPkgDir

if [ ! -e ../$TargetBinPkgName ]
then
	echo "_prepare_test_item.sh: Binary package does not exists (../$TargetBinPkgName)" >&2
	exit 1
fi
cp -f ../$TargetBinPkgName $TargetPkgDir
BinPkg="$TargetPkgDir/$TargetBinPkgName"
if [ ! -e $BinPkg ]
then
	echo "_prepare_test_item.sh: Binary package does not exists ($BinPkg)" >&2
	exit 1
fi
echo "_prepare_test_item.sh: BinPkg: $BinPkg"
if [ ! -e ../$TargetDbgPkgName ]
then
	echo "_prepare_test_item.sh: Debug package does not exists (../$TargetDbgPkgName)" >&2
	exit 1
fi
cp -f ../$TargetDbgPkgName $TargetPkgDir
DbgPkg="$TargetPkgDir/$TargetDbgPkgName"
if [ ! -e $DbgPkg ]
then
	echo "_prepare_test_item.sh: Debug package does not exists ($DbgPkg)" >&2
	exit 1
fi
echo "_prepare_test_item.sh: DbgPkg: $DbgPkg"


############ update test information ################

if ! set_prepared "$ReleaseVersion" "$LastCommitId" "$BinPkg" "$DbgPkg"
then
	echo "_prepare_test_item.sh: Failed to set prepared ($ReleaseVersion, $LastCommitId, $BinPkg, $DbgPkg" >&2
	exit 1
fi

cd -

exit 0


