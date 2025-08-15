include ./config.mk

SUBDIRS = default \
	  wm8994 \
	  mc1n2 \
	  levante \
	  twl6040 \
	  brcm \
	  wm1811 \
	  msm \
	  msm7x27
datafiles = default.conf \
	    wm8994.conf \
	    mc1n2.conf \
	    levante.conf \
	    twl6040.conf \
	    brcm.conf \
	    wm1811.conf \
	    msm.conf\
	    msm7x27.conf

all-local: $(datafiles)

datafiledir= $(BASE_PATH)
datafile_DATA= $(datafiles)

