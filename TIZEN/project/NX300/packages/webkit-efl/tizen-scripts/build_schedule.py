#! /usr/bin/python
###################################################################
# webkit-efl release package script
# scripted by jungjik.lee
###################################################################
# user defines
#year =      2011
#month =     11
#day =       14
#hour =      11
#minute =    00

pkg_path = "/.."
debug = False
###################################################################
# import
import os
import sys
import string
import datetime
import threading
###################################################################
# functions
def yes_no(value,yes = None,no = None):
    yes_no = raw_input(" is it correct? [%s] [y|n] > " % value )
    if yes_no == 'yes' or yes_no == 'YES' or yes_no == 'y' or yes_no == 'Y':
        if yes:
            print yes
        pass
    else:
        if no:
            print no
        print "exit abnormally"
        sys.exit()

def exe_command(command):
    if debug == True:
        print command
    else:
        os.system(command)

###################################################################

year = string.atoi(raw_input(" year >>> "))
month = string.atoi(raw_input(" month >>> "))
day = string.atoi(raw_input(" day >>> "))
hour = string.atoi(raw_input(" hour >>> "))
minute = string.atoi(raw_input(" minute >>> "))

date_time = datetime.datetime(year,month,day,hour,minute)
yes_no("building schedule [%s] > " % date_time)

working_path = os.getcwd()
webkit_path = working_path + pkg_path
os.chdir(webkit_path)
yes_no("working path [%s] > " % os.getcwd())

print "---------------------"
print "morning build running"
print "---------------------"

def do_build():
    print "-----------------"
    print "starting building"
    print "-----------------"
    exe_command("git reset --hard")
    exe_command("git pull")
    exe_command("sbs -e dpkg-buildpackage -b")
    print "------------------"
    print "building completed"
    print "------------------"
    current = datetime.datetime.now()
    print "------------------"
    print "finish time = %s" % current
    print "------------------"

    print "------------------"
    print "installing pkgs"
    print "------------------"
    exe_command("sbs -et dpkg -i ../libwebkit-engine_*.deb")
    exe_command("sbs -et dpkg -i ../libwebkit-engine-dev_*.deb")

    sys.exit(1)

due_date = datetime.datetime( year, month, day, hour, minute )
def check_time():
    current = datetime.datetime.now()
    print "waiting.... current time ( %s )" % current
    if current > due_date:
        do_build()
    t = threading.Timer(600.0, check_time) # 600 sec = 10 minute
    t.start()

t = threading.Timer(600.0, check_time) # 600 sec = 10 minute
t.start()

