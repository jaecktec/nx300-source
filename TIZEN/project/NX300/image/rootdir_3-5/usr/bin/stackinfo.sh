#!/bin/bash
# Listup stack informations
#
# Create 
# Jeon, Seungchul <sc.jun@samsung.com>
# 2013-02-11
#

app_pid=`pidof di-camera-app-nx300`

stack_info="`cat /proc/$app_pid/maps | grep stack: | awk '{ print $1, $6 }'`"
echo "  TID STACK             SP       Size    Used Thread name"
echo "-----------------------------------------------------------------"
for line in $stack_info
do
	if [ "`echo $line | grep stack`" ]; then
		tid="`echo $line | sed -e 's/\[stack://g' -e 's/\]//g'`"
		thread_info="`ps -eLo esp,tid,comm | grep -rw $tid`"
		esp="`echo $thread_info | awk '{ print $1 }'`"
		thread_name="`echo $thread_info | awk '{ print $3 }'`"
		printf "%5s %s-%s %s %s %s %s\n" $tid $start $end $esp $stack_size $(( 16#$end - 16#$esp )) $thread_name
	else
		start="`echo $line | awk '{split($0, a, "-"); print a[1]}'`"
		end="`echo $line | awk '{split($0, a, "-"); print a[2]}'`"
		stack_size="`echo $(( 16#$end - 16#$start ))`"
	fi
done
