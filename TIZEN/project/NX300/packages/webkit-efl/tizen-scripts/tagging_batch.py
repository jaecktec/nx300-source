#! /usr/bin/python
###################################################################
# webkit-efl release package script
# scripted by jungjik.lee
###################################################################
# import
import os
import sys
from webkit2 import *

###################################################################
# check --webkit2 arguments
webkit2 = 0
for i in range(1, len(sys.argv)):
    if sys.argv[i] == "--webkit2":
        webkit2 = 1

###################################################################
# user defines
if os.environ.has_key("TAG_NAME"):
    tag_name = os.environ["TAG_NAME"] # ex) "1.3.12r97578-1slp2+8"
else:
    tag_name = ""

if os.environ.has_key("DUPLOAD"):
    dupload = os.environ["DUPLOAD"]
else:
    dupload = "slp2-unstable"

pkg_path = "/.."
debug = False

##################################################################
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
# read tag name
if tag_name == None or tag_name == "":
    # read tag_name from tag_name_file
    try:
        tag_name = raw_input("input tag version ex) 1.3.12r80988-1slp2+62  > ")
        yes_no(tag_name)
    except:
        print "no tag name and tag name file"
        sys.exit()

if webkit2:
    webkit_name = "webkit2-efl"
else:
    webkit_name = "webkit-engine"
version_name = "%s_%s" % (webkit_name, tag_name)

###################################################################
# move to working path
working_path = os.getcwd()
webkit_path = working_path + pkg_path
os.chdir(webkit_path)
yes_no("working path [%s] > " % os.getcwd())

###################################################################
# move to working path
yes_no("version name [%s] > " % version_name)
yes_no("pkg upload server [%s] > " % dupload )
exe_command("git tag -m %s %s" % ( version_name, version_name ) )
exe_command("git push --tags")

# create source package
if webkit2:
    change_debian_directory_for_webkit2()
exe_command("sbs -e dpkg-buildpackage -S -I.git -ILayoutTests -Iwebkit-efl-contributions")
if webkit2:
    restore_webkit1_debian_directory()

size = 0
try:
    print "File name >> [%s]" % ( "%s.tar.gz" % version_name )
    size = os.path.getsize("../%s.tar.gz" % version_name)
except:
    print "stopped here! found an error while getting the file size."
    sys.exit()
yes_no(" the size of package %d MB " % (int(size) / 1024 / 1024))

# check package size
os.chdir(webkit_path+"/..")

# upload package
if webkit2:
    print "everything has been done! please upload your package after webkit2-efl is synchronized with webkit-efl."
else:
    yes_no("do you want to upload [%s_source.changes]" % version_name)
    exe_command("dupload --to %s %s_source.changes" % (dupload,version_name))
    print "everything has been done!, just wait until you receive the success email."
