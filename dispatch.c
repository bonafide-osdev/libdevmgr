#include "devmgr/devmgr.h"
#include "devmgr/devmgr_ipc.h"
#include "os.h"
#include "diag.h"

bool dispatch_devmgr_ipc(thread_num from, u32 code, void * data, size_t size) {
	struct devmgr_request * r;
	
	if (code != code_new_device) return false;	
	if (from.pid != find_devmgr_thread().pid) return false;
	
	r = (struct devmgr_request *)data;
	
	if (r->all.new_device.size > size) {
		dprintf("Warning: dispatch_devmgr_ipc got a too small buffer\n");
		return true;
	}
	
	if (cb_new_device(r->all.new_device.parent, r->all.new_device.yourself,
		r->all.new_device.device_type, (void *)(&r->all.new_device.data[0]),
		r->all.new_device.size - sizeof(*r))) {
			r->all.myself = r->all.new_device.yourself;
			send_ipc(from, code_new_success, r, sizeof(*r), NULL, 0);
		} else {
			r->all.myself = r->all.new_device.yourself;
			send_ipc(from, code_new_failure, r, sizeof(*r), NULL, 0);
		}
		
	return true;
}
