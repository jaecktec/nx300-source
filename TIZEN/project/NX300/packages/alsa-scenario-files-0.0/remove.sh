#!/bin/sh

sbs -e make distclean
sbs -e make clean

rm -rf debian/alsa-scenario-scn-data-0-base.install
rm -rf debian/alsa-scenario-scn-data-0-wm8994.install
rm -rf debian/alsa-scenario-scn-data-0-mc1n2.install
rm -rf debian/alsa-scenario-scn-data-0-levante.install
rm -rf debian/alsa-scenario-scn-data-0-twl6040.install
rm -rf debian/alsa-scenario-scn-data-0-wm1811.install
rm -rf debian/alsa-scenario-scn-data-0-msm.install
rm -rf debian/alsa-scenario-scn-data-0-msm7x27.install

rm -rf debian/alsa-scenario-scn-data-0-base.substvars
rm -rf debian/alsa-scenario-scn-data-0-wm8994.substvars
rm -rf debian/alsa-scenario-scn-data-0-mc1n2.substvars
rm -rf debian/alsa-scenario-scn-data-0-levante.substvars
rm -rf debian/alsa-scenario-scn-data-0-twl6040.substvars
rm -rf debian/alsa-scenario-scn-data-0-wm1811.substvars
rm -rf debian/alsa-scenario-scn-data-0-msm.substvars
rm -rf debian/alsa-scenario-scn-data-0-msm7x27.substvars

rm -rf debian/alsa-scenario-scn-data-0-base
rm -rf debian/alsa-scenario-scn-data-0-wm8994
rm -rf debian/alsa-scenario-scn-data-0-mc1n2
rm -rf debian/alsa-scenario-scn-data-0-levante
rm -rf debian/alsa-scenario-scn-data-0-twl6040
rm -rf debian/alsa-scenario-scn-data-0-wm1811
rm -rf debian/alsa-scenario-scn-data-0-msm
rm -rf debian/alsa-scenario-scn-data-0-msm7x27

rm Makefile.in
rm files/Makefile.in
rm files/default/Makefile.in
rm files/wm8994/Makefile.in
rm files/mc1n2/Makefile.in
rm files/levante/Makefile.in
rm files/twl6040/Makefile.in
rm files/wm1811/Makefile.in
rm files/msm/Makefile.in
rm files/msm7x27/Makefile.in

rm aclocal.m4
rm ltmain.sh
rm m4/ltsugar.m4
rm m4/ltversion.m4

rm build-stamp
rm -rf debian/files
