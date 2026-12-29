//              ---- init.c ----
// this source code (making up part of the library for the DevMgr engine)
// is copyright 2007 Scott Parlane, ALL RIGHTS RESERVED
// this code is covered by the BGL (BFOS Global License)

#include "string.h"

#include "internal.h"

cap_id __devmgr_cap = { CAP_ALL };
u32 __devmgr_driver = 0;

// Copy a name into a packet (which is all 0s). false: it's too long
bool __devmgr_set_name(char *to, size_t size, const char *name){
	size_t length = strlen(name);
	if(length >= size){
		return false;
	}
	memcpy(to, name, length);
	return true;
}

bool devmgr_driv_init(const char *name, const char *subclass, const char *class){
	devmgr_driver_set_info ddsi = {
		.header = HEADER(DEVMGR_DRIVER_SET_INFO, ddsi),
		.subclass = (subclass != NULL),
	};
	if(__devmgr_driver != 0 || name == NULL || class == NULL
			|| !__devmgr_set_name(ddsi.name, sizeof(ddsi.name), name)
			|| !__devmgr_set_name(ddsi.classname, sizeof(ddsi.classname), class)
			|| (subclass != NULL && !__devmgr_set_name(ddsi.subclassname, sizeof(ddsi.subclassname), subclass))){
		return false;
	}
	set_description(name);

	// devmgr's the first to say something (it's what loader told it about us)
	devmgr_add_driver dad;
	size_t s;
	do{
		__devmgr_cap.id = CAP_ALL; // (from anyone, and then it says who)
		s = ipc_recv(&__devmgr_cap, &dad, sizeof(dad), NULL, 0, true);
	}while(s != sizeof(dad) || dad.header.type != DEVMGR_ADD_DRIVER);
	__devmgr_driver = dad.id;

	// Tell it about us
	ddsi.id.DMD = __devmgr_driver;
	return SEND(ddsi);
}

cap_id devmgr_get_cap(void){
	return __devmgr_cap;
}
