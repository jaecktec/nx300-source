#!/bin/sh

check_ums()
{
	nr_mnt_dev=`/usr/bin/stat -c %d /opt`
	nr_ums_dev=`/usr/bin/stat -c %d /opt/media`
	if [[ $nr_mnt_dev = $nr_ums_dev ]]
	then
		/bin/echo "UMS connection is closed. Mount UMS on target."
		umount /opt/media 2> /dev/null

		mount -a -t vfat
		  
		/usr/bin/sys_event device_ums_removed
	fi
}

/bin/echo "reset ums mount point"
#check_ums #FEATURE_NX300

