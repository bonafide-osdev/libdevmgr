#include "devmgr/devmgr.h"
#include "devmgr/devmgr_ipc.h"
#include "diag.h"
#include "malloc.h"
#include "string.h"

device_t new_device(device_t parent, hash_t driver, void * data, size_t size) {
	device_t result = INVALID_PID;
	
	// Make the structure for an IPC request
	struct devmgr_request * r =
		(struct devmgr_request *)malloc(sizeof(*r) + size);
		
	if (!r) {
		dprintf("Warning: new_device ran out of memory!\n");
		return result;
	}
	
	memcpy(&r->all.new_device.data[0], data, size);
	r->all.new_device.parent = parent;
	r->all.new_device.driver = driver;
	r->all.new_device.size = sizeof(*r) + size;
	
	struct ipc_mesg ipc_out = { .to = find_devmgr(), .message = code_new_device,
		.copy_data = r, .copy_length = sizeof(*r) + size };
	struct ipc_mesg ipc_in = { .copy_data = &result, .copy_length = sizeof(result) };
	send_ipc(&ipc_out, &ipc_in);
	free(r);
		
	return result;
}
