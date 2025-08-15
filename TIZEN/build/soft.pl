// 릴리즈 담당자가 사용하는 파일

[build 서버]
$ cd proj/TIZEN/build
$ make firmware

[sdcard에 복사]
proj/TIZEN/build/binary/firmware/nx300.bin
proj/TIZEN/build/soft.pl

[업그레이드 실행]
업그레이드 완료되면, sdcard에 pcache.list 생김

[sdcard/pcache.list를 build/binary로 복사]

[build 서버]
$ cd proj/TIZEN/build
$ ./release.sh 

==> page cache list가 갱신된 nx300.bin이 다시 생성되며,
릴리즈 폴더로 전송됨.
