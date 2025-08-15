#!/bin/sh

case $1 in
"make")
CMD="-b"
DEB_MOVE=1
;;
"clean")
CMD="-e debian/rules clean"
DEB_MOVE=0
;;
*)
echo run.sh [make] [clean]
exit 1
;;
esac

cd hostapd
sbs ${CMD}
cd ..
if [ ${DEB_MOVE} -eq 1 ]; then
	mv *.changes hostapd
	mv *.deb hostapd
fi


cd wpa_supplicant
sbs ${CMD}
cd ..
if [ ${DEB_MOVE} -eq 1 ]; then
mv *.changes wpa_supplicant
mv *.deb wpa_supplicant
fi
