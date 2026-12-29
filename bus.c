//              ---- bus.c ----
// this source code (making up part of the library for the DevMgr engine)
// is copyright 2007 Scott Parlane, ALL RIGHTS RESERVED
// this code is covered by the BGL (BFOS Global License)

#include "string.h"

#include "internal.h"

bool devmgr_bus_make(const char *name, u32 D, devmgr_bus_ids *bus){
	devmgr_add_bus dab = {
		.header = HEADER(DEVMGR_ADD_BUS, dab),
		.id = { .DMD = __devmgr_driver, .D = D },
	};
	size_t length = strlen(name);
	if(length >= sizeof(dab.name)){
		return false;
	}
	memcpy(dab.name, name, length);
	if(!SEND(dab)){
		return false;
	}
	size_t s;
	do{
		cap_id from = __devmgr_cap;
		s = ipc_recv(&from, &dab, sizeof(dab), NULL, 0, true);
	}while(s != sizeof(dab) || dab.header.type != DEVMGR_ADD_BUS);
	*bus = dab.id;
	return bus->DMB != 0;
}

bool devmgr_bus_new_device(const devmgr_bus_ids *bus, u32 Did, u32 status){
	devmgr_bus_add_device dbad = {
		.header = HEADER(DEVMGR_BUS_ADD_DEVICE, dbad),
		.id = *bus,
		.Did = Did,
		.status = status,
	};
	return SEND(dbad);
}

bool devmgr_bus_device_gone(const devmgr_bus_ids *bus, u32 Did){
	devmgr_bus_remove_device dbrd = {
		.header = HEADER(DEVMGR_BUS_REMOVE_DEVICE, dbrd),
		.id = *bus,
		.Did = Did,
	};
	return SEND(dbrd);
}
