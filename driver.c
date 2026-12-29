//              ---- driver.c ----
// this source code (making up part of the library for the DevMgr engine)
// is copyright 2007 Scott Parlane, ALL RIGHTS RESERVED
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

bool devmgr_driv_find_class(const char *bus, u32 sort, u32 mask){
	devmgr_driver_find_class ddfc = {
		.header = HEADER(DEVMGR_DRIVER_FIND_CLASS, ddfc),
		.id = { __devmgr_driver },
		.sort = sort,
		.mask = mask,
	};
	return __devmgr_set_name(ddfc.bus, sizeof(ddfc.bus), bus) && SEND(ddfc);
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

bool devmgr_dev_connect(u32 dev){
	devmgr_device_connect ddc = {
		.header = HEADER(DEVMGR_DEVICE_CONNECT, ddc),
		.id = { __devmgr_driver },
		.Did = dev,
	};
	return SEND(ddc);
}

bool devmgr_dev_was_reset(u32 dev){
	devmgr_device_connect ddr = {
		.header = HEADER(DEVMGR_DEVICE_RESET, ddr),
		.id = { __devmgr_driver },
		.Did = dev,
	};
	return SEND(ddr);
}

u32 devmgr_dev_add_nonPnP(u32 Did){
	devmgr_driver_add_device ddad = {
		.header = HEADER(DEVMGR_DRIVER_ADD_DEVICE, ddad),
		.id = { __devmgr_driver },
		.Did = Did,
	};
	if(!SEND(ddad)){
		return 0;
	}
	size_t s;
	do{
		cap_id from = __devmgr_cap;
		s = ipc_recv(&from, &ddad, sizeof(ddad), NULL, 0, true);
	}while(s != sizeof(ddad) || ddad.header.type != DEVMGR_DRIVER_ADD_DEVICE);
	return ddad.DMid;
}
