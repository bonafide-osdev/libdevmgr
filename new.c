#include "devmgr/devmgr.h"
#include "devmgr/devmgr_ipc.h"
#include "diag.h"
#include "malloc.h"
#include "string.h"

device_t new_device(device_t parent, hash_t driver, void * data, size_t size) {
	thread_num result;
	
	// Make the structure for an IPC request
	struct devmgr_request * r =
		(struct devmgr_request *)malloc(sizeof(*r) + size);
		
	if (!r) {
		dprintf("Warning: new_device ran out of memory!\n");
		result.pid = -1;
		result.tid = -1;
		return result;
	}
	
	memcpy(&r->all.new_device.data[0], data, size);
	r->all.new_device.parent = parent;
	r->all.new_device.driver = driver;
	r->all.new_device.size = sizeof(*r) + size;
	
	send_ipc(find_devmgr_thread(), code_new_device, r, sizeof(*r) + size,
		NULL, 0);
	free(r);
		
	result = find_devmgr_thread();
	result.tid = -1;
		
	receive_ipc_from_code(result, code_new_result,
		&result, sizeof(thread_num), NULL, 0);
		
	return result;
}
