#! /usr/bin/python
###################################################################
# webkit-efl release package script
# scripted by jungjik.lee
###################################################################
# import
import sys
import os
import time
from webkit2 import *

###################################################################
# check --webkit2 arguments
webkit2 = 0
for i in range(1, len(sys.argv)):
    if sys.argv[i] == "--webkit2":
        webkit2 = 1

###################################################################
# user defines
if os.environ.has_key("CHANGE_LOG_NAME"):
    name = os.environ["CHANGE_LOG_NAME"]
else:
    name = ""

if os.environ.has_key("EMAIL_ADDRESS"):
    email = os.environ["EMAIL_ADDRESS"]
else:
    email = ""

if os.environ.has_key("TAG_NAME"):
    tag_name = os.environ["TAG_NAME"] # ex) "1.3.12r97578-1slp2+8"
else:
    tag_name = ""

if os.environ.has_key("GIT_REPO"):
    git_repo = os.environ["GIT_REPO"]
else:
    if webkit2:
        git_repo = "165.213.149.219:29418/slp/pkgs/w/webkit2-efl"
    else:
        git_repo = "165.213.149.219:29418/slp/pkgs/w/webkit-efl"

pkg_path = "/.."
debug = False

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
        exit()

def exe_command(command):
    if debug == True:
        print command
    else:
        os.system(command)

def exit():
    if webkit2:
        restore_webkit1_debian_directory()
    sys.exit()

###################################################################
# change working directory
working_path = os.getcwd()
webkit_path = working_path + pkg_path
os.chdir(webkit_path)
yes_no("working path = [%s]" % os.getcwd())

###################################################################
# confirm variables
if name == None or name == "":
    name = raw_input("what's your name? > ")
    yes_no(name)
else:
    yes_no("name = [%s]" % name)

if email == None or email == "":
    email = raw_input("what's your email? > ")
    yes_no(email)
else:
    yes_no("e-mail = [%s]" % email)

if git_repo == None or git_repo == "":
    git_repo = raw_input("input tag version ex) <ip>:package_path  > ")
    yes_no(git_repo)

if tag_name == None or tag_name == "":
    tag_name = raw_input("input tag version ex) 1.3.12r80988-1slp2+62  > ")
    yes_no(tag_name)
else:
    yes_no("new version = [%s]" % tag_name)

###################################################################
# clean untracked files
print "\r\nclean untracked files\r\n"
exe_command("git clean -d -f")

###################################################################
# prepare for WebKit2
if webkit2:
    change_debian_directory_for_webkit2()
    signal.signal(signal.SIGHUP, exit_signal_handler)
    signal.signal(signal.SIGINT, exit_signal_handler)
    signal.signal(signal.SIGQUIT, exit_signal_handler)
    signal.signal(signal.SIGTERM, exit_signal_handler)

###################################################################
# create change log
print "\r\ncreate change log\r\n"
exe_command("git log -n200 --pretty=format:'  * %an : %s' > temp_changelog.txt")

tmp_changelog = open("temp_changelog.txt","r")
lines = tmp_changelog.readlines()
temp_changelog = []
update_count = 0

for line in lines:
    tmp_line = line
    tmp_line = tmp_line.lower()
    tmp_line = tmp_line.replace(" ","")
    # skip the merge log
    if line.find("Merge \"") > 0:
        continue
    # break when it meets previous '[Release] Update changelog'
    if webkit2:
        if tmp_line.find("[release]updatechangelogforwebkit2-efl") > 0:
            break
        else:
            if line.find("[WK2]") > 0:
                temp_changelog.append(line)
    else:
        if tmp_line.find("[release]updatechangelogforwebkit-efl") > 0:
            break
        else:
            temp_changelog.append(line)

exe_command("rm temp_changelog.txt")

if len(temp_changelog) == 0:
    print "\r\nno change log\r\n"
    exit()

time = time.strftime("%a, %d %b %Y %H:%M:%S +0900\n", time.localtime())
if webkit2:
    webkit_name = "webkit2-efl"
else:
    webkit_name = "webkit-engine"
new_changelog = []
new_changelog.append("%s (1:%s) unstable; urgency=low\n" % (webkit_name, tag_name))
new_changelog.append("\n")
new_changelog.append("  * Git : %s\n" % git_repo[git_repo.find('/')+1:] )
new_changelog.append("  * Tag : %s_%s\n" % (webkit_name, tag_name))
new_changelog.append("\n")
new_changelog = new_changelog + temp_changelog
new_changelog.append("\n")
new_changelog.append(" -- %s <%s>  %s\n" % (name, email, time))

old_changelog_file = open("debian/changelog","r")
old_changelog = old_changelog_file.readlines()
old_changelog_file.close()

new_changelog_file = open("debian/changelog","w")
for new_line in new_changelog:
    new_changelog_file.write(new_line)

for old_line in old_changelog:
    new_changelog_file.write(old_line)
new_changelog_file.close()

###################################################################
# edit change log
print "\r\nedit changelog\r\n"
exe_command("vi debian/changelog")

###################################################################
# check change log
print "\r\ncheck changelog\r\n"
if webkit2:
    restore_webkit1_debian_directory()
    exe_command("git diff debian-for-webkit2-efl/changelog")
else:
    exe_command("git diff debian/changelog")
yes_no("diff data")

###################################################################
# add and push changelog
print "\r\nmerging changelog\r\n"
yes_no("do you want to add and push the changelog > ")
if webkit2:
    exe_command("git add Source/cmake/OptionsTizen.cmake")
    exe_command("git add debian-for-webkit2-efl/changelog")
    pkg_name = "Webkit2-EFL " + tag_name
else:
    exe_command("git add debian/changelog")
    pkg_name = "Webkit-EFL " + tag_name
exe_command("git commit -m '[Release] Update changelog for %s'" % pkg_name)
exe_command("git push origin HEAD:refs/for/master")

###################################################################
# it's done
print "\r\nit's done. execute tagging_pkg_release.py after finishing the review.\r\n"

