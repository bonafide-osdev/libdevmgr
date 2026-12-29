//              ---- internal.h ----
// this source code (making up part of the library for the DevMgr engine)
// is copyright 2007 Scott Parlane, ALL RIGHTS RESERVED
// this code is covered by the BGL (BFOS Global License)

#ifndef internal_h
#define internal_h

#include "sys/os.h"
#include "devmgr/devmgr.h"

// Set by devmgr_driv_init:
extern cap_id __devmgr_cap; // how to talk to devmgr
extern u32 __devmgr_driver; // its id for us

// Copy a name into a packet (which is all 0s). false: it's too long
bool __devmgr_set_name(char *to, size_t size, const char *name);

// The header of a packet of this type, for data like this
#define HEADER(TYPE, DATA) { TYPE, sizeof(DATA) - sizeof(devmgr_packet) }

// Send a packet to devmgr
#define SEND(DATA) ipc_reply(__devmgr_cap, &(DATA), sizeof(DATA), NULL, 0)

#endif
