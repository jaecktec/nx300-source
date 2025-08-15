#!/bin/bash

if [ -e /mnt/ubi1/snap_count ]; then
	rm -rf /mnt/ubi1/snap_count
fi

if [ -e /tmp/warm_count ]; then
	rm -rf /tmp/warm_count
fi

sync
