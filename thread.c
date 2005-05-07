#include "devmgr/devmgr_ipc.h"
#include "locks.h"
#include "os.h"

static lock thread_lock = initial_lock;
static thread_num thread = {(pid_t)-1, (tid_t)-1};

thread_num find_devmgr_thread(void) {
	return find_ipc_threadsafe("devmgr", &thread_lock, &thread);
}
