#! /usr/bin/python
###################################################################
# webkit-efl release package script
# scripted by jungjik.lee
###################################################################
# user defines
pkg_path = "/.."
debug = False
###################################################################
# import
import os
import sys
###################################################################
# functions
def exe_command(command):
    if debug == True:
        print command
    else:
        os.system(command)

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

###################################################################
working_path = os.getcwd()
webkit_path = working_path + pkg_path
os.chdir(webkit_path)
yes_no("working path [%s] > " % os.getcwd())

exe_command("git log -n200 --pretty=format:'  * %an    %s' > temp_changelog.txt")

tmp_changelog = open("temp_changelog.txt","r")
lines = tmp_changelog.readlines()
tmp_changelog.close()

temp_changelog = []

print "\r\nskipping merge log---------------------\r\n"
found = 0
for line in lines:
    tmp_line = line
    tmp_line = tmp_line.lower()
    tmp_line = tmp_line.replace(" ","")
    if line.find("Merge \"") > 0:
        # skip the merge log
        print "SKIP %s " % line[:len(line)-1]
        continue
    else:
        temp_changelog.append(line)
    if tmp_line.find("[release]updatechangelogforwebkit-efl") > 0:
        # break when it meets second previous '[Release] Update changelog'
        found = found + 1
        if found == 2:
            break

print "\r\nnew changelog--------------------------\r\n"
for line in temp_changelog:
    print line[:len(line)-1]

exe_command("rm temp_changelog.txt")

if len(temp_changelog) == 0:
    print "no change log"
    sys.exit()

print "\r\n-- end of changelog --\r\n"
