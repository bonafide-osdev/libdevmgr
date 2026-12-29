//              ---- engine.c ----
// this source code (making up part of the library for the DevMgr engine)
// is copyright 2007 Scott Parlane, ALL RIGHTS RESERVED
// this code is covered by the BGL (BFOS Global License)

#include "stdlib.h"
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

static bool ask_for(const char *classname, bool wait){
	devmgr_find_class defc = {
		.header = HEADER(DEVMGR_ENGINE_FIND_CLASS, defc),
		.id = engine_id,
		.wait = wait,
	};
	size_t length = strlen(classname);
	if(engine_id == 0 || length >= sizeof(defc.classname)){
		return false;
	}
	memcpy(defc.classname, classname, length);
	return SEND(defc);
}

bool devmgr_want_class(const char *classname){
	return ask_for(classname, true);
}

struct known {
	struct known *next;
	cap_id cap;
	u32 driver;
};
static struct known *known = NULL;

bool devmgr_remember_driver(cap_id cap, u32 driver){
	struct known *k = malloc(sizeof(*k));
	if(k == NULL){
		return false;
	}
	*k = (struct known){ known, cap, driver };
	known = k;
	return true;
}

u32 devmgr_driver_id(cap_id cap){
	const struct known *k = known;
	while(k != NULL && k->cap.id != cap.id){
		k = k->next;
	}
	return (k != NULL) ? k->driver : 0;
}

void devmgr_forget_driver(cap_id cap){
	for(struct known **p = &known; *p != NULL; p = &(*p)->next){
		struct known *k = *p;
		if(k->cap.id == cap.id){
			*p = k->next;
			free(k);
			return;
		}
	}
}

bool devmgr_ask_driver(devmgr_driver_about *about){
	about->header = (devmgr_packet)HEADER(DEVMGR_DRIVER_ABOUT, *about);
	if(engine_id == 0 || !SEND(*about)){
		return false;
	}
	wait_for(DEVMGR_DRIVER_ABOUT, about, sizeof(*about), NULL);
	return about->state != devmgr_driver_none;
}

devmgr_restart_status devmgr_restart(const char *name){
	devmgr_driver_restart ddr = { .header = HEADER(DEVMGR_DRIVER_RESTART, ddr) };
	if(engine_id == 0 || !__devmgr_set_name(ddr.name, sizeof(ddr.name), name) || !SEND(ddr)){
		return devmgr_restart_no_driver;
	}
	wait_for(DEVMGR_DRIVER_RESTART, &ddr, sizeof(ddr), NULL);
	return ddr.status;
}

cap_id devmgr_find_by_class(const char *classname){
	cap_id driver = { 0 };
	devmgr_find_class defc;
	if(ask_for(classname, false)){
		wait_for(DEVMGR_ENGINE_FIND_CLASS, &defc, sizeof(defc), &driver);
	}
	return driver;
}
