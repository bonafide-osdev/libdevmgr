//              ---- engine.c ----
// this source code (making up part of the library for the DevMgr engine)
// is copyright 2007 ScottNZ LTD, ALL RIGHTS RESERVED
// this code is covered by the BGL (BFOS Global License)

#include "string.h"

#include "internal.h"

static u32 engine_id = 0; // devmgr's id for us

// Wait for a packet of this type and size from devmgr
static void wait_for(u32 type, void *packet, size_t size, cap_id *cap){
	const devmgr_packet *header = packet;
	while(1){
		cap_id from = __devmgr_cap;
		size_t s = ipc_recv(&from, packet, size, cap, (cap != NULL) ? 1 : 0, true);
		if(s == size && header->type == type){
			return;
		}
		if(s == 0){
			yield(); // (NPM's doesn't wait)
		}
	}
}

bool devmgr_init(cap_id cap){
	if(cap.id == 0 || engine_id != 0){
		return false;
	}
	__devmgr_cap = cap;
	devmgr_add_engine dae;
	wait_for(DEVMGR_ADD_ENGINE, &dae, sizeof(dae), NULL);
	engine_id = dae.id;
	return engine_id != 0;
}

cap_id devmgr_find_by_class(const char *classname){
	cap_id driver = { 0 };
	devmgr_find_class defc = {
		.header = HEADER(DEVMGR_ENGINE_FIND_CLASS, defc),
		.id = engine_id,
	};
	size_t length = strlen(classname);
	if(engine_id == 0 || length >= sizeof(defc.classname)){
		return driver;
	}
	memcpy(defc.classname, classname, length);
	if(SEND(defc)){
		wait_for(DEVMGR_ENGINE_FIND_CLASS, &defc, sizeof(defc), &driver);
	}
	return driver;
}
