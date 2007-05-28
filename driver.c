//              ---- driver.c ----
// this source code (making up part of the library for the DevMgr engine)
// is copyright 2007 ScottNZ LTD, ALL RIGHTS RESERVED
// this code is covered by the BGL (BFOS Global License)

#include "internal.h"

bool devmgr_driv_find_devices(u32 vend, u32 dev){
	devmgr_driver_find_device ddfd = {
		.header = HEADER(DEVMGR_DRIVER_FIND_DEVICE, ddfd),
		.id = { __devmgr_driver },
		.vend = vend,
		.dev = dev,
	};
	return SEND(ddfd);
}

bool devmgr_dev_get_info(u32 dev, devmgr_info_type dit, u32 extra){
	devmgr_device_get_info ddgi = {
		.header = HEADER(DEVMGR_DEVICE_GET_INFO, ddgi),
		.id = { __devmgr_driver },
		.Did = dev,
		.dit = dit,
		.info = { .extra = extra },
	};
	return SEND(ddgi);
}
