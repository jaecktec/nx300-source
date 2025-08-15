
#include <stdio.h>
#include <linux/input.h>
#include <sys/types.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/time.h>
#include <errno.h>
#include <appsvc.h>
#include <string.h>
#include <time.h>
#include <vconf.h>

#define BROWSER_VCONF_AUTOTEST_LOADING "db/browser/autotest/loading"
#define BROWSER_VCONF_AUTOTEST_LOAD_START "db/browser/autotest/load_start"
#define BROWSER_VCONF_AUTOTEST_LOAD_END "db/browser/autotest/load_end"
#define VCONFKEY_NETWORK_CONFIGURATION_CHANGE_IND "memory/dnet/network_config"

static int _print_usage()
{
	fprintf(stderr, "browser-auto-test loadurl <url>\n");
	fprintf(stderr, "browser-auto-test press <touchdevname> <x> <y>\n");
	fprintf(stderr, "browser-auto-test longpress <touchdevname> <x> <y> <interval>\n");
	fprintf(stderr, "browser-auto-test panning <touchdevname> <sx> <sy> <ex> <ey> <mvNum>\n");
	fprintf(stderr, "browser-auto-test zooming <touchdevname> <fx> <fy> <sx> <sy> <ex> <ey> <mvNum>\n");
	fprintf(stderr, "browser-auto-test test_started\n");
	fprintf(stderr, "browser-auto-test get [loading | load_start | load_end]\n");
	fprintf(stderr, "browser-auto-test is_network_connected\n");
	fprintf(stderr, "\n");
	return -1;
}

static int _load_url(char *uri)
{
	bundle *kb = NULL;
	int pid;

	if (NULL == uri) {
		fprintf(stderr, "%s() NULL uri\n", __FUNCTION__);
		return -1;
	}

	if (NULL == (kb = bundle_create())) {
		fprintf(stderr, "%s() Failed to create bundle\n", __FUNCTION__);
		return -1;
	}

	appsvc_set_operation(kb, "slp.appsvc.operation.DEFAULT");
	appsvc_set_mime(kb, "http.uri");
	appsvc_set_uri(kb, uri);
	appsvc_set_pkgname(kb, "com.samsung.browser");

	pid = appsvc_run_service(kb,0,NULL, NULL);
	if (0 > pid) {
		fprintf(stderr, "%s() Failed to run service (uri=%s)\n", __FUNCTION__, uri);
		return -1;
	}

	fprintf(stdout, "%d", pid);
	return 0;
}

static int _writeEventToDeviceNode(int touchdevfd, int type, int code, int value)
{
	if (0 > touchdevfd) {
		fprintf(stderr, "%s() invalid fd(%d)\n",touchdevfd);
		return -1;
	}
	struct input_event ev;
	gettimeofday(&ev.time, NULL);
	ev.type = type;
	ev.code = code;
	ev.value = value;
	if (0 > write(touchdevfd, &ev, sizeof(ev))) {
		fprintf(stderr, "%s() Failed to write event (%d, %d, %d)\n",
			__FUNCTION__, type, code, value);
		return -1;
	}
	fsync(touchdevfd);

	return 0;
}

static int __select_finger(int touchdevfd, int fingerid)
{
	static int _fingerid = -1;
	if (_fingerid == fingerid)
		return 0;

	_fingerid = fingerid;

	if (0 > _writeEventToDeviceNode(touchdevfd, EV_ABS, ABS_MT_SLOT, _fingerid))
		return -1;

	return 0;
}

static int __touchdown(int touchdevfd, int x, int y, int fingerid)
{
	static int _tracking_id[2] = {45, 46};
	if (0 > __select_finger(touchdevfd, fingerid))
		return -1;
	if (0 > _writeEventToDeviceNode(touchdevfd, EV_ABS, ABS_MT_TRACKING_ID,
					_tracking_id[fingerid]))
		return -1;
	if (0 > _writeEventToDeviceNode(touchdevfd, EV_ABS, ABS_MT_POSITION_X, x))
		return -1;
	if (0 > _writeEventToDeviceNode(touchdevfd, EV_ABS, ABS_MT_POSITION_Y, y))
		return -1;
	if (0 > _writeEventToDeviceNode(touchdevfd, EV_SYN, SYN_REPORT, 0))
		return -1;
	return 0;
}

static int __touchup(int touchdevfd, int fingerid)
{
	if (0 > __select_finger(touchdevfd, fingerid))
		return -1;
	if (0 > _writeEventToDeviceNode(touchdevfd, EV_ABS, ABS_MT_TRACKING_ID, -1))
		return -1;
	if (0 > _writeEventToDeviceNode(touchdevfd, EV_SYN, SYN_REPORT, 0))
		return -1;
	return 0;
}

static int __touchmove(int touchdevfd, int x, int y, int fingerid)
{
	if (0 > __select_finger(touchdevfd, fingerid))
		return -1;
	if (0 > _writeEventToDeviceNode(touchdevfd, EV_ABS, ABS_MT_POSITION_X, x))
		return -1;
	if (0 > _writeEventToDeviceNode(touchdevfd, EV_ABS, ABS_MT_POSITION_Y, y))
		return -1;
	if (0 > _writeEventToDeviceNode(touchdevfd, EV_SYN, SYN_REPORT, 0))
		return -1;
	return 0;
}

static int __gettouchdevfd(char *devname)
{
	int touchdevfd;

	if (NULL == devname) {
		fprintf(stderr, "%s() NULL devname\n", __FUNCTION__);
		return -1;
	}

	if (0 > (touchdevfd = open(devname, O_RDWR))) {
		fprintf(stderr, "%s() Failed to open touchdev(%s:%d)\n",
			__FUNCTION__, devname, errno);
		return touchdevfd;

	}

	return touchdevfd;
}

static int _press(char *devname, int x, int y, int interval)
{
	int touchdevfd;
	if (0 > (touchdevfd = __gettouchdevfd(devname)))
		return -1;

	if (0 > __touchdown(touchdevfd, x, y, 0)) {
		close(touchdevfd);
		return -1;
	}

	if (0 < interval)
		usleep(interval);

	if (0 > __touchup(touchdevfd, 0)) {
		close(touchdevfd);
		return -1;
	}

	close(touchdevfd);
	fprintf(stdout, "%s %s %d %d %d\n", interval>0?"longpress":"press", devname, x, y, interval);
	return 0;
}
static int _panning(char *devname, int sx, int sy, int ex, int ey, int mvNum)
{
	int touchdevfd;
	int i;
	if (0 > (touchdevfd = __gettouchdevfd(devname)))
		return -1;

	if (0 > __touchdown(touchdevfd, sx, sy, 0)) {
		close(touchdevfd);
		return -1;
	}

	for (i = 1; i <= mvNum; i++) {
		__touchmove(touchdevfd,
			    sx+(((ex-sx)/mvNum)*i),
			    sy+(((ey-sy)/mvNum)*i), 0);
		usleep(20000);
	}

	if (0 > __touchup(touchdevfd, 0)) {
		close(touchdevfd);
		return -1;
	}

	close(touchdevfd);
	fprintf(stdout, "panning %s %d %d %d %d %d\n", devname, sx, sy,
		ex, ey, mvNum);
	return 0;
}
static int _zooming(char *devname, int fx, int fy, int sx, int sy,
		    int ex, int ey, int mvNum)
{
	int touchdevfd;
	int i;
	if (0 > (touchdevfd = __gettouchdevfd(devname)))
		return -1;

	if (0 > __touchdown(touchdevfd, fx, fy, 0)) {
		close(touchdevfd);
		return -1;
	}

	if (0 > __touchdown(touchdevfd, sx, sy, 1)) {
		close(touchdevfd);
		return -1;
	}

	for (i = 1; i <= mvNum; i++) {
		__touchmove(touchdevfd,
			    sx+(((ex-sx)/mvNum)*i),
			    sy+(((ey-sy)/mvNum)*i), 1);
		usleep(20000);
	}

	if (0 > __touchup(touchdevfd, 1)) {
		close(touchdevfd);
		return -1;
	}

	if (0 > __touchup(touchdevfd, 0)) {
		close(touchdevfd);
		return -1;
	}

	close(touchdevfd);
	fprintf(stdout, "zooming %s %d %d %d %d %d %d %d\n", devname,
		fx, fy, sx, sy, ex, ey, mvNum);
	return 0;
}


int main(int argc, char** argv)
{
	if (2 > argc || NULL == argv) {
		return _print_usage();
	}

	if (0 == strcmp(argv[1], "loadurl")) {
		if (3 != argc) {
			return _print_usage();
		}

		return _load_url(argv[2]);
	}
	else if (0 == strcmp(argv[1], "press")) {
		if (5 != argc) {
			return _print_usage();
		}

		char *devname = argv[2];
		int x = atoi(argv[3]);
		int y = atoi(argv[4]);

		return _press(devname, x, y, 0);
	}
	else if (0 == strcmp(argv[1], "longpress")) {
		if (6 != argc) {
			return _print_usage();
		}

		char *devname = argv[2];
		int x = atoi(argv[3]);
		int y = atoi(argv[4]);
		int interval = atoi(argv[5]);

		return _press(devname, x, y, interval);
	}
	else if (0 == strcmp(argv[1], "panning")) {
		if (8 != argc) {
			return _print_usage();
		}

		char *devname = argv[2];
		int sx = atoi(argv[3]);
		int sy = atoi(argv[4]);
		int ex = atoi(argv[5]);
		int ey = atoi(argv[6]);
		int mvNum = atoi(argv[7]);

		return _panning(devname, sx, sy, ex, ey, mvNum);
	}
	else if (0 == strcmp(argv[1], "zooming")) {
		if (10 != argc) {
			return _print_usage();
		}

		char *devname = argv[2];
		int fx = atoi(argv[3]);
		int fy = atoi(argv[4]);
		int sx = atoi(argv[5]);
		int sy = atoi(argv[6]);
		int ex = atoi(argv[7]);
		int ey = atoi(argv[8]);
		int mvNum = atoi(argv[9]);

		return _zooming(devname, fx, fy, sx, sy, ex, ey, mvNum);
	}
	else if (0 == strcmp(argv[1], "test_started")) {
		if (0 != vconf_set_int(BROWSER_VCONF_AUTOTEST_LOADING, 1)) {
			fprintf(stderr, "%s() failed to set loading as start\n", __FUNCTION__);
			return -1;
		}
		if (0 != vconf_set_int(BROWSER_VCONF_AUTOTEST_LOAD_START, 0)) {
			fprintf(stderr, "%s() failed to set load_start\n", __FUNCTION__);
			return -1;
		}
		if (0 != vconf_set_int(BROWSER_VCONF_AUTOTEST_LOAD_END, 0)) {
			fprintf(stderr, "%s() failed to set load_end\n", __FUNCTION__);
			return -1;
		}
		return 0;
	}
	else if (0 == strcmp(argv[1], "get")) {
		if (0 == strcmp(argv[2], "loading")) {
			int tmp;
			if (0 != vconf_get_int(BROWSER_VCONF_AUTOTEST_LOADING, &tmp)) {
				fprintf(stderr, "%s() failed to get loading\n", __FUNCTION__);
				return -1;
			}
			fprintf(stdout, "%d", tmp);
			return 0;
		}
		else if (0 == strcmp(argv[2], "load_start")) {
			int tmp;
			if (0 != vconf_get_int(BROWSER_VCONF_AUTOTEST_LOAD_START, &tmp)) {
				fprintf(stderr, "%s() failed to get load start\n", __FUNCTION__);
				return -1;
			}
			fprintf(stdout, "%d", tmp);
			return 0;
		}
		else if (0 == strcmp(argv[2], "load_end")) {
			int tmp;
			if (0 != vconf_get_int(BROWSER_VCONF_AUTOTEST_LOAD_END, &tmp)) {
				fprintf(stderr, "%s() failed to get load finish\n", __FUNCTION__);
				return -1;
			}
			fprintf(stdout, "%d", tmp);
			return 0;
		}
		else
			return _print_usage();
	}
	else if (0 == strcmp(argv[1], "is_network_connected")) {
		int config = -1;

		if (0 != vconf_get_int(VCONFKEY_NETWORK_CONFIGURATION_CHANGE_IND,
				       &config)) {
			fprintf(stderr, "failed to load config\n");
			return 1;
		}
		if ( 1 == config ) {
			fprintf(stdout, "on\n");
			return 0;
		}
		else {
			fprintf(stdout, "off\n");
			return 0;
		}
	}
	else {
		return _print_usage();
	}
}




