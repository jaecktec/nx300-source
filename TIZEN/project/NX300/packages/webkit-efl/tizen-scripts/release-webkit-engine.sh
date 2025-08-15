#!/bin/sh
# To release webkit-engine - 2010.02.01(Gyuyoung Kim)

if [ -n "$1" ]; then
	cd ..
	cd ./build-obj
	rm -rf *
	cd ..
	cd autotools
	rm -rf *
	cd ..
	git reset --hard
	git pull
	dch -i
	git add ./debian/changelog
	git commit -m "[Release] Update changelog for WebKit-EFL"
	git push
	git tag -m $1 $1
	git push --tags
	dpkg-buildpackage -S -rfakeroot -I.git -ILayoutTests
	dupload --to slp2-unstable ../$1_source.changes
else
	echo " Please add tag !!."
	echo " [Usage] ./release-webkit-engien.sh tag"
        echo " [Example] ./release-webkit-engine.sh webkit-engine_r64377-1slp2+104"
fi
