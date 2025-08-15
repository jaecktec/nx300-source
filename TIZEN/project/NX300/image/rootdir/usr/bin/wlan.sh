#!/bin/sh

DRV_PATH=/lib/modules
CONF_FILE_DIR=/tmp/wolf-client

# Driver path
DRIVER1=$DRV_PATH/cfg80211.ko
DRIVER2=$DRV_PATH/ath6kl_sdio.ko

UDHCPD_PID=/var/run/udhcpd.pid
INTERFACE=wlan0

check_hw()
{
	lsmod | grep cfg80211 > /dev/null
	if [ $? -ne 0 ]; then
		insmod $DRIVER1
		insmod $DRIVER2 ath6kl_p2p=1
		sleep 1
	fi
}

rfkill_unblock()
{
	if rfkill list | grep blocked | grep yes > /dev/null               
        then                                                               
        	rfkill unblock wlan                                        
        fi
}

rfkill_block()
{
	if rfkill list | grep blocked | grep no > /dev/null               
        then                                                               
        	rfkill block wlan                                        
        fi
}

clean_supplicant()
{
	if pidof wpa_supplicant > /dev/null
	then
		killall wpa_supplicant
	fi
	if pidof hostapd > /dev/null
	then
		killall hostapd
	fi
}

start_dhcpc()
{
	killall -SIGTERM udhcpc
	/sbin/udhcpc -i ${INTERFACE} -s /usr/bin/dhcpc.sh &
}

release_dhcpc()
{
	killall -SIGUSR2 udhcpc
}

stop_dhcpc()
{
	killall -SIGTERM udhcpc
}

start_dhcpd()
{
	if [ -f $UDHCPD_PID ];
	then
		echo "kill udhcpd"
		killall udhcpd
	fi
	ifconfig ${INTERFACE} $1 up
	/usr/sbin/udhcpd $CONF_FILE_DIR/dhcpd.conf -f &
}

stop_dhcpd()
{
	if pidof udhcpd > /dev/null
	then                                                                    
		killall udhcpd                 
	fi
	if ifconfig | grep wlan0 > /dev/null
	then
		ifconfig ${INTERFACE} 0
	fi
}

start()
{
	echo start wlan.sh
	check_hw
	#rfkill_unblock
	clean_supplicant
	ifconfig wlan0 up
	/usr/sbin/wpa_supplicant -Dnl80211 -iwlan0 -c/data/misc/wifi/wpa_supplicant.conf -u -B
}

stop()
{
	echo stop wlan.sh
	clean_supplicant
	rfkill_block
}

start_softap()
{
	echo start_softap wlan.sh
	check_hw
	rfkill_unblock
	clean_supplicant
	ifconfig wlan0 up
	/usr/sbin/hostapd $CONF_FILE_DIR/hostapd.conf -B
}

stop_softap()
{
	echo stop_softap wlan.sh
	if pidof udhcpc > /dev/null
	then
		release_dhcpc
		stop_dhcpc
	fi
	if pidof udhcpd > /dev/null
	then
		stop_dhcpd
	fi
	clean_supplicant
	rfkill_block
}

start_p2p()
{
	echo start_p2p wlan.sh
	check_hw
	rfkill_unblock
	clean_supplicant
	ifconfig wlan0 up
	sleep 1;
	/usr/sbin/wpa_supplicant -Dnl80211 -iwlan0 -c$CONF_FILE_DIR/wpa_supplicant.p2p.conf -u -B
}

stop_p2p()
{
	echo stop_p2p wlan.sh
	if pidof udhcpc > /dev/null                                 
	then
		release_dhcpc
		stop_dhcpc
	fi
	if pidof udhcpd > /dev/null                                 
	then
		stop_dhcpd
	fi
	clean_supplicant
	rfkill_block
}

case $1 in
	"start")
		start
		;;
	"stop")
		stop
		;;
	"start_dhcpc")
		start_dhcpc
		;;
	"release_dhcpc")
		release_dhcpc
		;;
	"stop_dhcpc")
		stop_dhcpc
		;;
	"start_dhcpd")
		start_dhcpd $2
		;;
	"stop_dhcpd")
		stop_dhcpd
		;;
	"start_softap")
		start_softap
		;;
	"stop_softap")
		stop_softap
		;;
	"start_p2p")
		start_p2p
		;;
	"stop_p2p")
		stop_p2p
		;;
	*)
		echo wlan.sh [start] [stop] [start_dhcpc] [release_dhcpc] [stop_dhcpc] [start_dhcpd] [stop_dhcpd] [start_softap] [stop_softap] [start_p2p] [stop_p2p] [mfton] [mftoff] [rftest]
		exit 1
		;;
esac
