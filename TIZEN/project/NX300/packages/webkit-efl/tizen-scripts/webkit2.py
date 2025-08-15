#! /usr/bin/python
###################################################################
# script for webkit2 functions
###################################################################
import os
import signal

debian_webkit2 = 0
def change_debian_directory_for_webkit2():
    print "change debian directory for webkit2"
    os.system("mv debian debian-for-webkit-efl")
    os.system("mv debian-for-webkit2-efl debian")
    global debian_webkit2
    debian_webkit2 = 1

def restore_webkit1_debian_directory():
    print "restore webkit1 debian directory"
    global debian_webkit2
    if debian_webkit2:
        os.system("mv debian debian-for-webkit2-efl")
        os.system("mv debian-for-webkit-efl debian")
        debian_webkit2 = 0

def exit_signal_handler(signum, frame):
    restore_webkit1_debian_directory()
