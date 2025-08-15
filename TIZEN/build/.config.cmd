deps_config := \
	../config/slp.comm.in \
	../config/slp.web.in \
	../config/slp.camera.in \
	../config/bootloader.config.in \
	/home/openuser/TIZEN/config/slp.config.in

.config include/config.h: $(deps_config)

$(deps_config):
