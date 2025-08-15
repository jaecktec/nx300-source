
PKGS=appsvc vconf

all:
	gcc -g -o auto-test-tool `pkg-config --cflags ${PKGS}` auto-test-tool.cpp `pkg-config --libs ${PKGS}`

clean:
	rm auto-test-tool


